#ifndef PACKAGE_DECORATOR_H_
#define PACKAGE_DECORATOR_H_

#include "Package.h"
#include "IEntityDecorator.h"
#include "Robot.h"


/**
 * @class PackageDecorator
 * @brief Base decorator for packages, enabling additional functionality
 * without modifying the original Package class.
 */
class PackageDecorator : public IEntityDecorator<Package> {
 public:
     /**
     * @brief Constructs the decorator by wrapping a Package.
     * @param p Pointer to the Package to decorate.
     */
    PackageDecorator(Package* p) : IEntityDecorator(p) {}
    /**
     * @brief Returns the destination of the package.
     */
    virtual Vector3 getDestination() const override {
        return sub->getDestination();
      }
    /**
     * @brief Returns the movement strategy name.
     */
      virtual std::string getStrategyName() const override {
        return sub->getStrategyName();
      }
    /**
     * @brief Returns the Robot that owns this package.
     */
      virtual Robot* getOwner() const override {
        return sub->getOwner();
      }
     /**
     * @brief Indicates whether the package still requires delivery.
     */   
      virtual bool requiresDelivery() const override {
        return sub->requiresDelivery();
      }
    /**
     * @brief Sets the movement strategy name.
     */
      virtual void setStrategyName(std::string strategyName_) override {
        sub->setStrategyName(strategyName_);
      }
    /**
     * @brief Updates the packages state.
     * @param dt Delta time.
     */
      virtual void update(double dt) override {
        sub->update(dt);
      }
    /**
     * @brief Init delivery with the given owner robot.
     * @param owner The Robot 
     */  
      virtual void initDelivery(Robot* owner) override {
        sub->initDelivery(owner);
      }
    /**
     * @brief Hands off the package
     */
      virtual void handOff() override {
        sub->handOff();
      }

};

#endif