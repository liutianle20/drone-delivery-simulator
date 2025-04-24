#ifndef SHIIPPINGQUEUE_H
#define SHIIPPINGQUEUE_H

#include <vector>
#include <string>
#include "observer/IPublisher.h"
#include "PriorityShipping.h"
#include "Package.h"

class ShippingQueue : public IPublisher {
 public:
  ShippingQueue() = default;
  void changePriority(Package* package, PriorityShipping* newPriority);
  void addPackage(Package* package);
  void removePackage(Package* package);
  Package* getNextDelivery();
  std::string getNoRush();
  std::string getStandard();
  std::string getExpedited();

 private:
  std::vector<Package*> noRush;
  std::vector<Package*> standard;
  std::vector<Package*> expedited;
};

#endif