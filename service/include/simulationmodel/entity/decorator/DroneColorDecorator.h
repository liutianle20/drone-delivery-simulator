#ifndef DRONE_COLOR_DECORATOR_H
#define DRONE_COLOR_DECORATOR_H

#include "Drone.h"
#include "DroneDecorator.h"
#include "IEntityPublisher.h"
#include "Package.h"

/**
 * @class DroneColorDecorator
 * @brief Adds visual color state to a Drone for visual purposes.
 */
class DroneColorDecorator : public DroneDecorator {
 private:
  double hue = 0;
  double saturation = 0;
  double light = 0;
  double distToPackage = -1;
  double distToDestination = -1;

 public:
   /**
   * @brief Wrap a Drone with a DroneColorDecorator.
   * @param d The drone to decorate
   * @param h hue value.
   * @param s saturation value.
   * @param l lightness value.
   */
  DroneColorDecorator(Drone* d, double = 0, double = 0, double = 0);
    /**
   * @brief Gets the current color of the drone
   * @return A string representing the drone's color.
   */
  std::string getColor() const;
   /**
   * @brief Sets the color values of the drone.
   * @param h Hue value.
   * @param s Saturation value.
   * @param l Lightness value.
   */
  void setColor(double h, double s, double l);
    /**
   * @brief Updates the drone's internal state and color based on movement.
   * @param dt Delta time.
   */
  void update(double dt);
  /**
   * @brief Adds an IEntityObserver to be notified of updates.
   * @param o Pointer to the observer.
   */
  void addIEntityObserver(const IEntityObserver* o);
    /**
   * @brief Removes an IEntityObserver from the notification list.
   * @param o Pointer to the observer.
   */
  void removeIEntityObserver(const IEntityObserver* o);
  /**
   * @brief Notifies all IEntityObservers with a message and sender.
   * @param msg The message to send.
   * @param sender The IEntity that triggered the notification.
   */
  void notifyIEntityObservers(const std::string& msg, IEntity* sender);
};

#endif  // DRONE_COLOR_DECORATOR_H