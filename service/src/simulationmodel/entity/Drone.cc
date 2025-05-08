#define _USE_MATH_DEFINES
#include "Drone.h"

#include <cmath>
#include <limits>

#include "AstarStrategy.h"
#include "BeelineStrategy.h"
#include "BfsStrategy.h"
#include "DfsStrategy.h"
#include "DijkstraStrategy.h"
#include "Package.h"
#include "SimulationModel.h"
#include "WeatherControl.h"
#include "DataCollection.h"

Drone::Drone(const JsonObject& obj) : IEntity(obj) { available = true; }

Drone::~Drone() {
  if (toPackage) delete toPackage;
  if (toFinalDestination) delete toFinalDestination;
}

void Drone::getNextDelivery() {
  if (model) {
    package = model->scheduledDeliveries.getNextDelivery();

    if (package) {
      std::string message = "";
      // check for encrypted package 
      if (auto* encrypted = dynamic_cast<PackageEncryptionDecorator*>(package)) {
        std::string encryption = encrypted->getEncryptionName();
        // display additional encryption information
        message = getName() + " heading to: " + package->getName() + " with " + encryption;
      } else {
        message = getName() + " heading to: " + package->getName();
      }
      notifyObservers(message);
      available = false;
      pickedUp = false;

      Vector3 packagePosition = package->getPosition();
      Vector3 finalDestination = package->getDestination();

      toPackage = new BeelineStrategy(position, packagePosition);

      if (toPackage) {
        package->headingTo = true;
      }

      std::string strat = package->getStrategyName();
      if (strat == "astar") {
        toFinalDestination = new AstarStrategy(
            packagePosition, finalDestination, model->getGraph());
      } else if (strat == "dfs") {
        toFinalDestination = new DfsStrategy(packagePosition, finalDestination,
                                             model->getGraph());
      } else if (strat == "bfs") {
        toFinalDestination = new BfsStrategy(packagePosition, finalDestination,
                                             model->getGraph());
      } else if (strat == "dijkstra") {
        toFinalDestination = new DijkstraStrategy(
            packagePosition, finalDestination, model->getGraph());
      } else {
        toFinalDestination =
            new BeelineStrategy(packagePosition, finalDestination);
      }
    }
  }
}

void Drone::update(double dt) {
  // Move drone with wind
  Vector3 wind = WeatherControl::getInstance()->getWindVector();
  Vector3 drone_position = this->getPosition() + (wind * dt);
  this->setPosition(drone_position);

  // notify sky reaper with drone location
  std::string skyreaperMessage = "SkyReaperProximityAlert: ";
  notifyIEntityObservers(skyreaperMessage, this);
  if (engaged){
    if (conflictEnded && !losePackage){
      std::string message = getName() + " kept this safe: " + package->getName();
      notifyObservers(message);
      engaged = false;
      conflictEnded = false;
      losePackage = false;
    }
    if (conflictEnded && losePackage){
      std::string message = getName() + " lost package: " + package->getName();
      notifyObservers(message);
      delete toFinalDestination;
      toFinalDestination = nullptr;
      engaged = false;
      conflictEnded = false;
      losePackage = false;
      // tell simulation model the package should be deleted
      
      auto *encrypted = dynamic_cast<PackageEncryptionDecorator *>(getPackage());
      encrypted->confiscated = true;
      package = nullptr;
      available = true;
      pickedUp = false;
    }
    return;
  }

  if (available) getNextDelivery();

  if(toPackage && package && !(package->headingTo)) {
    getNextDelivery();
  }

  if (toPackage) {
    toPackage->move(this, dt);

    if (toPackage->isCompleted()) {
      std::string message = getName() + " picked up: " + package->getName();
      DataCollection::GetInstance()->UpdateDeliveryAttempt(*this);
      notifyObservers(message);
      delete toPackage;
      toPackage = nullptr;
      pickedUp = true;
      package->pickedUp = true;
      package->headingTo = false;
    }
  } else if (toFinalDestination) {
    toFinalDestination->move(this, dt);

    if (package && pickedUp) {
      package->setPosition(position);
      package->setDirection(direction);
    }

    if (toFinalDestination->isCompleted()) {
      std::string message = getName() + " dropped off: " + package->getName();
      notifyObservers(message);
      delete toFinalDestination;
      toFinalDestination = nullptr;
      package->handOff();
      model->scheduledDeliveries.removePackage(package);
      model->getShippingQueue();
      package = nullptr;
      available = true;
      pickedUp = false;

      DataCollection::GetInstance()->UpdateDeliveryCompletion(*this);
    }
  }
}

Package* Drone::getPackage() { return package; };
