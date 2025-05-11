#ifndef IPUBLISHER_H_
#define IPUBLISHER_H_

#include <set>
#include <string>

#include "IObserver.h"
/**
 * @interface IPublisher
 * @brief Interface for entities that can publish notifications to observers
 */
class IPublisher {
 public:
  /**
   * @brief Adds an observer to receive notifications.
   * @param o Pointer to the IObserver to add.
   */
  virtual void addObserver(const IObserver* o);
  /**
   * @brief Removes an observer so it no longer receives notifications.
   * @param o Pointer to the IObserver to remove.
   */
  virtual void removeObserver(const IObserver* o);
  /**
   * @brief Notifies all registered observers with a message
   * @param message The notification message.
   */
  virtual void notifyObservers(const std::string& message);

 private:
  std::set<const IObserver*> observers;
};

#endif  // IPUBLISHER_H_
