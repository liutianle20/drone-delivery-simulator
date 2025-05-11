#ifndef I_ENTITY_OBSERVER_H_
#define I_ENTITY_OBSERVER_H_

#include <string>

class IEntity;
/**
 * @interface IEntityObserver
 * @brief Interface for observing entities with sender.
 */
class IEntityObserver {
 public:
  /**
   * @brief Receives notifications with a sender entity.
   * @param msg The notification message
   * @param sender The notifying entity
   */
  virtual void notifyWithSender(const std::string& message,
                                IEntity* sender) const = 0;
};

#endif
