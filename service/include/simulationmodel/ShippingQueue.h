#ifndef SHIIPPINGQUEUE_H
#define SHIIPPINGQUEUE_H

#include <vector>

#include "Package.h"
#include "PriorityShipping.h"
#include "observer/IPublisher.h"
#include "util/json.h"

/**
 * @class ShippingQueue
 * @brief The data structure that manages the shipping queue for packages.
 *
 * The ShippingQueue object has e queues, representing shipping queue in 3
 * different states.
 */
class ShippingQueue : public IPublisher {
 public:
  /**
   * @brief Default constructor for ShippingQueue.
   */
  ShippingQueue() = default;
  /**
   * @brief Changes the priority of a package to a new priority, removing it
   * from the old queue and adding it to the new one.
   * @param package The package to change the priority of.
   * @param newPriority The new priority shipping state for the package.
   */
  void changePriority(Package* package, PriorityShipping* newPriority);
  /**
   * @brief Adds a package to the appropriate queue based on its priority.
   * @param package The package to add to the queue.
   */
  void addPackage(Package* package);
  /**
   * @brief Removes a package from the appropriate queue based on its priority.
   * @param package The package to remove from the queue.
   */
  void removePackage(Package* package);
  /**
   * @brief Gets the next package to be delivered based on priority. The drone
   * calls this method to acqure the next package to deliver.
   */
  Package* getNextDelivery();
  /**
   * @brief Gets the no rush queue.
   * @return The no rush queue as a JsonArray.
   */
  JsonArray getNoRush() const;
  /**
   * @brief Gets the standard queue.
   * @return The standard queue as a JsonArray.
   */
  JsonArray getStandard() const;
  /**
   * @brief Gets the expedited queue.
   * @return The expedited queue as a JsonArray.
   */
  JsonArray getExpedited() const;

 private:
  std::vector<Package*> noRush;
  std::vector<Package*> standard;
  std::vector<Package*> expedited;
};

#endif