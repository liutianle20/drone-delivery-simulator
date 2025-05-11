#include "IEntityPublisher.h"

void IEntityPublisher::addIEntityObserver(const IEntityObserver* o) {
  Entityobservers.insert(o);
}

void IEntityPublisher::removeIEntityObserver(const IEntityObserver* o) {
  Entityobservers.erase(o);
}

void IEntityPublisher::notifyIEntityObservers(const std::string& message,
                                              IEntity* sender) {
  for (auto& o : Entityobservers) {
    o->notifyWithSender(message, sender);
  }
}
