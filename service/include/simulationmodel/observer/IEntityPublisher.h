#ifndef I_ENTITY_PUBLISHER_H_
#define I_ENTITY_PUBLISHER_H_

#include <set>
#include <string>

#include "IEntityObserver.h"

class IEntityPublisher {
 public:
  virtual void addIEntityObserver(const IEntityObserver* o);
  virtual void removeIEntityObserver(const IEntityObserver* o);
  virtual void notifyIEntityObservers(const std::string& message, IEntity* sender);

 private:
  std::set<const IEntityObserver*> Entityobservers;
};

#endif  // I_ENTITY_PUBLISHER_H_
