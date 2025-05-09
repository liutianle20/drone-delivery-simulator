#include "Package.h"

#include "Robot.h"

Package::Package(const JsonObject& obj) : IEntity(obj) {}

Package::~Package() {
  if (priority) {
    delete priority;
  }
}

Vector3 Package::getDestination() const { return destination; }

std::string Package::getStrategyName() const { return strategyName; }

Robot* Package::getOwner() const { return owner; }

bool Package::requiresDelivery() const { return requiresDelivery_; }

void Package::setStrategyName(std::string strategyName_) {
  strategyName = strategyName_;
}

void Package::update(double dt) {}

void Package::initDelivery(Robot* owner) {
  this->owner = owner;
  owner->requestedDelivery = false;
  requiresDelivery_ = false;
  destination = owner->getPosition();
}

void Package::handOff() {
  if (owner) {
    owner->receive(this);
  }
  delivered = true;
}

void Package::setPriority(PriorityShipping* priority) {
  if (this->priority) {
    delete this->priority;
  }
  this->priority = priority;
  this->priority->set_context(this);
  if (priority->getLevel() == 1) {
    notifyObservers(getName() + " is  set to No Rush");
  } else if (priority->getLevel() == 2) {
    notifyObservers(getName() + " is set to Standard");
  } else if (priority->getLevel() == 3) {
    notifyObservers(getName() + " is set to Expedited");
  } 
}

void Package::changePriority(PriorityShipping* newPriority) {
  if (this->priority) {
    if (this->priority->getLevel() == newPriority->getLevel()) {
      // No need to change priority
      return;
    }
    setPriority(newPriority);
  }
}