#ifndef Sky_Reaper_H_
#define Sky_Reaper_H_

#include "IEntity.h"
#include "IStrategy.h"
#include "IObserver.h"
#include "IEntityObserver.h"

#include <vector>


class Drone;
class Package;

class SkyReaper : public IEntity, public IObserver, public IEntityObserver {
 public:
  SkyReaper(const JsonObject& obj);

  ~SkyReaper();

  void update(double dt);
  void notify(const std::string& message) const override;
  void notifyWithSender(const std::string &msg, IEntity *sender) const override;

private:
  Vector3 homePosition = Vector3(-1,-1,-1);
  mutable IStrategy* movement = nullptr;
  mutable Drone* targetDrone = nullptr;
  mutable std::vector<Package*> escapedPackages;

  mutable bool engaged = false;
  double radius = 254.0;
  mutable bool chasing = false;
  mutable double conflictTimer = 0.0;
};

#endif
