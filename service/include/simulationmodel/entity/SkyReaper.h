#ifndef Sky_Reaper_H_
#define Sky_Reaper_H_

#include <vector>

#include "IEntity.h"
#include "IEntityObserver.h"
#include "IObserver.h"
#include "IStrategy.h"

class Drone;
class Package;
/**
 * @class SkyReaper
 * @brief An adversarial entity that pursues drones and attempts to decrypt
 * their packages. Moves in euler space.
 */
class SkyReaper : public IEntity, public IObserver, public IEntityObserver {
 public:
  /**
   * @brief Constructs the SkyReaper with initial parameters.
   * @param obj JSON object containing init data.
   */
  SkyReaper(const JsonObject& obj);
  /**
   * @brief Destructor.
   */
  ~SkyReaper();
  /**
   * @brief Updates the SkyReaper’s state and actions.
   * @param dt Delta time.
   */
  void update(double dt);

  /**
   * @brief Receives notifications.
   * @param message The notification message
   */
  void notify(const std::string& message) const override;
  /**
   * @brief Receives notifications with a sender entity.
   * @param msg The notification message
   * @param sender The notifying entity
   */
  void notifyWithSender(const std::string& msg, IEntity* sender) const override;

 private:
  Vector3 homePosition = Vector3(-1, -1, -1);
  mutable IStrategy* movement = nullptr;
  mutable Drone* targetDrone = nullptr;
  mutable std::vector<Package*> escapedPackages;

  mutable bool engaged = false;
  double radius = 254.0;
  mutable bool chasing = false;
  mutable double conflictTimer = 0.0;
};

#endif
