#ifndef DRONE_DECORATOR_H_
#define DRONE_DECORATOR_H_

#include "Drone.h"
#include "IEntityDecorator.h"
#include "Robot.h"
/**
 * @class DroneDecorator
 * @brief Base decorator for extending Drone functionality.
 */
class DroneDecorator : public IEntityDecorator<Drone> {
 public:
   /**
   * @brief Constructs a DroneDecorator wrapping the given Drone.
   * @param d The Drone to decorate.
   */
  DroneDecorator(Drone* d) : IEntityDecorator(d) {}
    /**
   * @brief Delegates to the underlying Drone's getNextDelivery().
   */
  virtual void getNextDelivery() { return sub->getNextDelivery(); };
  /**
   * @brief Delegates to the underlying Drone's getPackage().
   * @return Pointer to the currently assigned Package.
   */
  virtual Package* getPackage() { return sub->getPackage(); };
};

#endif