#include "SimulationModel.h"

#include "DroneFactory.h"
#include "Expedited.h"
#include "HelicopterFactory.h"
#include "HumanFactory.h"
#include "NoRush.h"
#include "PackageFactory.h"
#include "RobotFactory.h"
#include "Standard.h"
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
  scheduledDeliveries.addObserver(this);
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
  int priority = 2;
  if (details.contains("priority")) {
    priority = details["priority"];
  }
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

  Package* deliveringPackage = nullptr;
  if (scheduledDeliveries.getNextDelivery() && scheduledDeliveries.getNextDelivery()->headingTo) {
    deliveringPackage = scheduledDeliveries.getNextDelivery();
  }

  PriorityShipping* priorityShipping = nullptr;
  if (package) {
    if (priority == 1) {
      priorityShipping = new NoRush(package);
    } else if (priority == 2) {
      priorityShipping = new Standard(package);
    } else if (priority == 3) {
      priorityShipping = new Expedited(package);
    }
  }

  if (receiver && package && priorityShipping) {
    // decorate package w/ encryption decorator
    package->initDelivery(receiver);
    std::string strategyName = details["search"];
    std::string encryptionType = details["encryptionType"];
    package->setStrategyName(strategyName);
    package->setPriority(priorityShipping);
    scheduledDeliveries.addPackage(package);
    package->setEncryptionType(details["encryptionType"]);
    controller.sendEventToView("DeliveryScheduled", details);
    getShippingQueue();
  }

  if (deliveringPackage && deliveringPackage->headingTo && (deliveringPackage->getPriority() < scheduledDeliveries.getNextDelivery()->getPriority())) {
    // Drone gets next delivery
    deliveringPackage->headingTo = false;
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
    auto it = entities.find(id);
    if (it != entities.end() && it->second) {
      dcm->WriteSummaryRow(*(it->second));
    }
    removeFromSim(id);
  }
  removed.clear();
}

void SimulationModel::stop(void) {}

void SimulationModel::removeFromSim(int id) {
  IEntity* entity = entities[id];
  if (entity) {
    if (Package* pkg = dynamic_cast<Package*>(entity)) {
      scheduledDeliveries.removePackage(pkg);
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

void SimulationModel::getShippingQueue() const {
  JsonObject details;
  details["noRush"] = scheduledDeliveries.getNoRush();
  details["standard"] = scheduledDeliveries.getStandard();
  details["expedited"] = scheduledDeliveries.getExpedited();
  this->controller.sendEventToView("ShippingQueue", details);
}

void SimulationModel::changePriority(const JsonObject& details) {
  IEntity* entity = nullptr;
  entity = entities[details["id"]];
  int priority = 2;
  if (details.contains("priority")) priority = details["priority"];
  if (!entity) {
    return;
  }
  Package* package = nullptr;
  if (Package* p = dynamic_cast<Package*>(entity)) {
    package = p;
  } else {
    return;
  }

  if (package->pickedUp) {
    return;
  }

  Package* deliveringPackage = nullptr;
  if (scheduledDeliveries.getNextDelivery() && scheduledDeliveries.getNextDelivery()->headingTo) {
    deliveringPackage = scheduledDeliveries.getNextDelivery();
  }

  if (package->getPriority() == priority) {
    // No need to change priority
    return;
  }


  PriorityShipping* priorityShipping = nullptr;
  if (package) {
    if (priority == 1) {
      priorityShipping = new NoRush(package);
    } else if (priority == 2) {
      priorityShipping = new Standard(package);
    } else if (priority == 3) {
      priorityShipping = new Expedited(package);
    }
  }

  if (package && priorityShipping) {
    scheduledDeliveries.changePriority(package, priorityShipping);
    controller.sendEventToView("PriorityChanged", details);
    getShippingQueue();
  }

  if (deliveringPackage && deliveringPackage->headingTo && (deliveringPackage->getPriority() < scheduledDeliveries.getNextDelivery()->getPriority())) {
    // Drone gets next delivery
    deliveringPackage->headingTo = false;
  }

}