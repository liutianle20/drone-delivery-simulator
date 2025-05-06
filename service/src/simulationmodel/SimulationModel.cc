#include "SimulationModel.h"

#include "DroneFactory.h"
#include "HelicopterFactory.h"
#include "HumanFactory.h"
#include "PackageFactory.h"
#include "RobotFactory.h"
#include "PackageEncryptionDecorator.h"
#include "SkyReaperFactory.h"

#include <cstdlib> 
#include <ctime>


#include "WeatherControl.h"

SimulationModel::SimulationModel(IController& controller)
    : controller(controller), dcm(DataCollection::GetInstance()) {
  srand(time(NULL));
  entityFactory.addFactory(new DroneFactory());
  entityFactory.addFactory(new PackageFactory());
  entityFactory.addFactory(new RobotFactory());
  entityFactory.addFactory(new HumanFactory());
  entityFactory.addFactory(new HelicopterFactory());
  entityFactory.addFactory(new SkyReaperFactory());
  dcm->addObserver(this);
}

SimulationModel::~SimulationModel() {
  // Delete dynamically allocated variables
  for (auto& [id, entity] : entities) {
    delete entity;
  }
  delete graph;
}

IEntity* SimulationModel::createEntity(const JsonObject& entity) {
  std::string name = entity["name"];
  JsonArray position = entity["position"];
  std::cout << name << ": " << position << std::endl;

  IEntity* myNewEntity = nullptr;
  if (myNewEntity = entityFactory.createEntity(entity)) {
    // Call AddEntity to add it to the view
    myNewEntity->linkModel(this);
    controller.addEntity(*myNewEntity);
    entities[myNewEntity->getId()] = myNewEntity;
    // Add the simulation model as a observer to myNewEntity
    myNewEntity->addObserver(this);

    // check if new entity is a drone
    if (Drone* d = dynamic_cast<Drone*>(myNewEntity)){
      
      // find sky reaper
      for (auto& [id, entity] : entities) {
        if (SkyReaper* s = dynamic_cast<SkyReaper*>(entity)){
          std::cout << "added observer\n";
          d->addIEntityObserver(s);
        }
      }
    }
  }

  return myNewEntity;
}

void SimulationModel::removeEntity(int id) { removed.insert(id); }

/// Schedules a Delivery for an object in the scene
void SimulationModel::scheduleTrip(const JsonObject& details) {
  std::string name = details["name"];
  JsonArray start = details["start"];
  JsonArray end = details["end"];
  std::cout << name << ": " << start << " --> " << end << std::endl;

  Robot* receiver = nullptr;

  for (auto& [id, entity] : entities) {
    if (name == entity->getName()) {
      if (Robot* r = dynamic_cast<Robot*>(entity)) {
        if (r->requestedDelivery) {
          receiver = r;
          break;
        }
      }
    }
  }

  PackageEncryptionDecorator* package = nullptr;

  for (auto& [id, entity] : entities) {
    if (name + "_package" == entity->getName()) {
      if (PackageEncryptionDecorator* p = dynamic_cast<PackageEncryptionDecorator*>(entity)) {
        if (p->requiresDelivery()) {
          package = p;
          break;
        }
      }
    }
  }

  if (receiver && package) {
    // decorate package w/ encryption decorator
    package->initDelivery(receiver);
    std::string strategyName = details["search"];
    std::string encryptionType = details["encryptionType"];
    package->setStrategyName(strategyName);
    package->setEncryptionType(details["encryptionType"]);
    scheduledDeliveries.push_back(package);
    controller.sendEventToView("DeliveryScheduled", details);
  }
}

const routing::Graph* SimulationModel::getGraph() const { return graph; }

void SimulationModel::setGraph(const routing::Graph* graph) {
  if (this->graph) delete this->graph;
  this->graph = graph;
}

/// Updates the simulation
void SimulationModel::update(double dt) {
  dcm->IncrementUpdateCount();
  // Pass time difference onto weather
  WeatherControl::getInstance()->update(dt);
  
  for (auto& [id, entity] : entities) {
    if (auto* encrypted = dynamic_cast<PackageEncryptionDecorator*>(entity)) {
      if (encrypted->confiscated) {
        removed.insert(id);
        continue;
      }
    }
    entity->update(dt);
    controller.updateEntity(*entity);
    dcm->UpdateDistance(*entity);
  }
  for (int id : removed) {
    removeFromSim(id);
  }
  removed.clear();
}

void SimulationModel::stop(void) {}

void SimulationModel::removeFromSim(int id) {
  IEntity* entity = entities[id];
  if (entity) {
    for (auto i = scheduledDeliveries.begin(); i != scheduledDeliveries.end();
         ++i) {
      if (*i == entity) {
        scheduledDeliveries.erase(i);
        break;
      }
    }
    controller.removeEntity(*entity);
    entities.erase(id);
    delete entity;
  }
}

void SimulationModel::notify(const std::string& message) const {
  // ignore messages meant for only skyreaper
  if (message.size() >= 23 && message.substr(0,23) == "SkyReaperProximityAlert") {
    return;
  }
  JsonObject details;
  details["message"] = message;
  this->controller.sendEventToView("Notification", details);
}
