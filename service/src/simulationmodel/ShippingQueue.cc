#include "ShippingQueue.h"

#include <iostream>

void ShippingQueue::addPackage(Package* package) {
  if (package->getPriority() == 1) {
    noRush.push_back(package);
    notifyObservers(package->getName() + " is added to No Rush Queue");
  } else if (package->getPriority() == 2) {
    standard.push_back(package);
    notifyObservers(package->getName() + " is added to Standard Queue");
  } else if (package->getPriority() == 3) {
    expedited.push_back(package);
    notifyObservers(package->getName() + " is added to Expedited Queue");
  }
}

void ShippingQueue::removePackage(Package* package) {
  if (package->getPriority() == 1) {
    noRush.erase(std::remove(noRush.begin(), noRush.end(), package),
                 noRush.end());
    notifyObservers(package->getName() + " is removed from No Rush Queue");
  } else if (package->getPriority() == 2) {
    standard.erase(std::remove(standard.begin(), standard.end(), package),
                   standard.end());
    notifyObservers(package->getName() + " is removed from Standard Queue");
  } else if (package->getPriority() == 3) {
    expedited.erase(std::remove(expedited.begin(), expedited.end(), package),
                    expedited.end());
    notifyObservers(package->getName() + " is removed from Expedited Queue");
  }
}

void ShippingQueue::changePriority(Package* package,
                                   PriorityShipping* newPriority) {
  if (package->getPriority() == newPriority->getLevel()) {
    // No need to change priority
    return;
  }
  removePackage(package);
  package->changePriority(newPriority);
  addPackage(package);
}

Package* ShippingQueue::getNextDelivery() {
  Package* nextDelivery = nullptr;
  if (!expedited.empty()) {
    nextDelivery = expedited.front();
  } else if (!standard.empty()) {
    nextDelivery = standard.front();
  } else if (!noRush.empty()) {
    nextDelivery = noRush.front();
  }
  return nextDelivery;
}

JsonArray ShippingQueue::getNoRush() const {
  JsonArray packages;
  for (const auto& package : noRush) {
    JsonObject packageDetails;
    packageDetails["name"] = package->getName();
    packageDetails["id"] = package->getId();
    JsonValue jsonValue(packageDetails);
    packages.push(jsonValue);
  }
  return packages;
}

JsonArray ShippingQueue::getStandard() const {
  JsonArray packages;
  for (const auto& package : standard) {
    JsonObject packageDetails;
    packageDetails["name"] = package->getName();
    packageDetails["id"] = package->getId();
    JsonValue jsonValue(packageDetails);
    packages.push(jsonValue);
  }
  return packages;
}

JsonArray ShippingQueue::getExpedited() const {
  JsonArray packages;
  for (const auto& package : expedited) {
    JsonObject packageDetails;
    packageDetails["name"] = package->getName();
    packageDetails["id"] = package->getId();
    JsonValue jsonValue(packageDetails);
    packages.push(jsonValue);
  }
  return packages;
}