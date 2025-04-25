#ifndef SHIIPPINGQUEUE_H
#define SHIIPPINGQUEUE_H

#include <vector>
#include "observer/IPublisher.h"
#include "PriorityShipping.h"
#include "Package.h"
#include "util/json.h"

class ShippingQueue : public IPublisher {
 public:
  ShippingQueue() = default;
  void changePriority(Package* package, PriorityShipping* newPriority);
  void addPackage(Package* package);
  void removePackage(Package* package);
  Package* getNextDelivery();
  JsonArray getNoRush() const;
  JsonArray getStandard() const;
  JsonArray getExpedited() const;

 private:
  std::vector<Package*> noRush;
  std::vector<Package*> standard;
  std::vector<Package*> expedited;
};

#endif