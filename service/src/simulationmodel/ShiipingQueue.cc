#include "ShippingQueue.h"

void ShippingQueue::addPackage(Package* package) {
  if (package->getPriority() == 1) {
    noRush.push_back(package);
  } else if (package->getPriority() == 2) {
    standard.push_back(package);
  } else if (package->getPriority() == 3) {
    expedited.push_back(package);
  }
}

void ShippingQueue::removePackage(Package* package) {
  if (package->getPriority() == 1) {
    noRush.erase(std::remove(noRush.begin(), noRush.end(), package), noRush.end());
  } else if (package->getPriority() == 2) {
    standard.erase(std::remove(standard.begin(), standard.end(), package), standard.end());
  } else if (package->getPriority() == 3) {
    expedited.erase(std::remove(expedited.begin(), expedited.end(), package), expedited.end());
  }
}

void ShippingQueue::changePriority(Package* package, PriorityShipping* newPriority) {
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
    expedited.erase(expedited.begin());
  } else if (!standard.empty()) {
    nextDelivery = standard.front();
    standard.erase(standard.begin());
  } else if (!noRush.empty()) {
    nextDelivery = noRush.front();
    noRush.erase(noRush.begin());
  }
  return nextDelivery;
}

std::string ShippingQueue::getNoRush() {
  std::string result = "No Rush: ";
  for (const auto& package : noRush) {
    result += package->getName() + " ";
  }
  result += "\n";
  return result;
}

std::string ShippingQueue::getStandard() {
  std::string result = "Standard: ";
  for (const auto& package : standard) {
    result += package->getName() + " ";
  }
  result += "\n";
  return result;
}

std::string ShippingQueue::getExpedited() {
  std::string result = "Expedited: ";
  for (const auto& package : expedited) {
    result += package->getName() + " ";
  }
  result += "\n";
  return result;
}