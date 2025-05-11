#ifndef PACKAGE_H
#define PACKAGE_H

#include <vector>

#include "IEntity.h"
#include "math/vector3.h"
#include "state/PriorityShipping.h"
#include "util/json.h"

class Robot;

class Package : public IEntity {
 public:
  /**
   * @brief Constructor
   * @param obj JSON object containing the package's information
   */
  Package(const JsonObject& obj);

  /**
   * @brief Destructor
   */
  ~Package() override;

  /**
   * @brief copy constructor
   * @param package Package to copy
   */
  Package(const Package& package) = default;

  /**
   * @brief copy assignment operator
   * @param package Package to copy
   * @return reference to the copied package
   */
  Package& operator=(const Package& package) = default;

  /**
   * @brief Gets the Package's destination
   * @return The Package's destination
   */
  virtual Vector3 getDestination() const;

  /**
   * @brief Returns the name of the strategy for this package
   *
   * @returns String name of strategy
   */
  virtual std::string getStrategyName() const;

  /**
   * @brief Returns the owner of the package
   *
   * @return pointer to Robot owning the package
   */
  virtual Robot* getOwner() const;

  /**
   * @brief Returns whether or not the package needs to be delivered
   *
   * @return boolean value of the above statement
   */
  virtual bool requiresDelivery() const;

  /**
   * @brief Set the Strategy Name
   *
   * @param strategyName_ Strategy name
   */
  virtual void setStrategyName(std::string strategyName_);

  /**
   * @brief Updates the Package
   *
   * @param dt difference in time since last update
   */
  virtual void update(double dt);

  /**
   * @brief Sets the attributes for delivery
   *
   * @param owner Robot for the package to be delivered to
   */
  virtual void initDelivery(Robot* owner);

  /**
   * @brief Gives the robot/owner this package
   */
  virtual void handOff();

  /**
   * @brief Sets the priority of the package
   *
   * @param priority PriorityShipping state to set
   */
  virtual void setPriority(PriorityShipping* priority);

  /**
   * @brief Changes the priority of the package
   *
   * @param newPriority New priority to set
   */
  virtual void changePriority(PriorityShipping* newPriority);

  /**
   * @brief Get the priority level of the package
   * 
   * @return The priority level of the package in int
   */
  virtual int getPriority() const {
    if (priority) {
      return priority->getLevel();
    }
    return 0;
  }

  /**
   * @brief Sets the package as delivered
   */
  bool isDelivered() const { return delivered; }

  /**
   * @brief Sets the package as delivered
   */
  bool pickedUp = false;

 protected:
  bool requiresDelivery_ = true;
  bool delivered = false;
  Vector3 destination;
  std::string strategyName;
  Robot* owner = nullptr;
  PriorityShipping* priority = nullptr;
};

#endif  // PACKAGE_H
