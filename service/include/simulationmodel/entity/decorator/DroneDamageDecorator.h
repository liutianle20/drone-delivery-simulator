#ifndef DRONE_DAMAGE_DECORATOR_H
#define DRONE_DAMAGE_DECORATOR_H

#include "Drone.h"
#include "DroneDecorator.h"

#define UPDATE_INTERVAL 1
// For every unit of wind, how many units of damage
// should be dealt every update
#define DAMAGE_MULTIPLIER 0.05

/**
 * @class DroneDamageDecorator
 * @brief Emulates damage to a drone from the wind
 *
 * A Drone wrapped in a DroneDamageDecorator will have simulated
 * damage, limiting it's max speed based on it's remaining durability.
 * If a Drone hits a durability of 0, it will "crash" and be removed
 * from the simulation.
 */
class DroneDamageDecorator : public DroneDecorator {
 private:
  double timeSinceUpdate = 0;
  double durability = 100;
  SimulationModel* removeModel = nullptr;

 public:
  /**
   * @brief Wrap a Drone with a DroneDamageDecorator
   * @param d The Drone to wrap.
   */
  DroneDamageDecorator(Drone* d);

  /**
   * @brief Updates the drone's position and durability
   * @param dt Delta time
   */
  void update(double dt) override;

  /**
   * @brief Gets the speed of the Drone.
   * @return The speed of the Drone.
   */
  double getSpeed() const override;

  /**
   * @brief Gets the durability of the drone.
   * @return The durability of the drone.
   */
  double getDurability() const override { return durability; }

  void linkModel(SimulationModel* model) override {
    removeModel = model;
    DroneDecorator::linkModel(model);
  };
};

#endif