#ifndef I_ENTITY_OBSERVER_H_
#define I_ENTITY_OBSERVER_H_

#include <string>

class IEntity;

class IEntityObserver {
 public:
  virtual void notifyWithSender(const std::string& message, IEntity* sender) const = 0;
};

#endif
