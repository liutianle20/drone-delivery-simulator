#ifndef PACKAGE_DECORATOR_H_
#define PACKAGE_DECORATOR_H_

#include "Package.h"
#include "IEntityDecorator.h"
#include "Robot.h"

class PackageDecorator : public IEntityDecorator<Package> {
 public:
    PackageDecorator(Package* p) : IEntityDecorator(p) {}

    virtual Vector3 getDestination() const override {
        return sub->getDestination();
      }
    
      virtual std::string getStrategyName() const override {
        return sub->getStrategyName();
      }
    
      virtual Robot* getOwner() const override {
        return sub->getOwner();
      }
    
      virtual bool requiresDelivery() const override {
        return sub->requiresDelivery();
      }
    
      virtual void setStrategyName(std::string strategyName_) override {
        sub->setStrategyName(strategyName_);
      }
    
      virtual void update(double dt) override {
        sub->update(dt);
      }
    
      virtual void initDelivery(Robot* owner) override {
        sub->initDelivery(owner);
      }
    
      virtual void handOff() override {
        sub->handOff();
      }

};

#endif