#ifndef I_ENTITY_PUBLISHER_H_
#define I_ENTITY_PUBLISHER_H_

#include <set>
#include <string>

#include "IEntityObserver.h"
/**
 * @interface IEntityPublisher
 * @brief Interface for entities that can publish notifications to observers
 * with their entity.
 */
class IEntityPublisher {
 public:
  /**
   * @brief Adds an observer to receive notifications.
   * @param o Pointer to the IEntityObserver to add.
   */
  virtual void addIEntityObserver(const IEntityObserver* o);
  /**
   * @brief Removes an observer so it no longer receives notifications.
   * @param o Pointer to the IEntityObserver to remove.
   */
  virtual void removeIEntityObserver(const IEntityObserver* o);
  /**
   * @brief Notifies all registered observers with a message and sender entity.
   * @param message The notification message.
   * @param sender The IEntity that is the source of the notification.
   */
  virtual void notifyIEntityObservers(const std::string& message,
                                      IEntity* sender);

 private:
  std::set<const IEntityObserver*> Entityobservers;
};

#endif  // I_ENTITY_PUBLISHER_H_
