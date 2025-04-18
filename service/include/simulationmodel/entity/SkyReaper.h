#ifndef Sky_Reaper_H_
#define Sky_Reaper_H_

#include "IEntity.h"
#include "IStrategy.h"
#include "IObserver.h"

class SkyReaper : public IEntity, public IObserver {
 public:
  SkyReaper(const JsonObject& obj);

  ~SkyReaper();

  void update(double dt);
  void notify(const std::string& message) const override;

 private:
  Vector3 homePosition = Vector3(-1,-1,-1);
  IStrategy* movement = nullptr;
  IStrategy* toDrone = nullptr;
  bool engaged = false;
  double radius = 150.0;
};

#endif
