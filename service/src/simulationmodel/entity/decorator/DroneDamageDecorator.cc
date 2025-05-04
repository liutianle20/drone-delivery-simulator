#include "DroneDamageDecorator.h"

#include "WeatherControl.h"
#include "SimulationModel.h"

DroneDamageDecorator::DroneDamageDecorator(Drone* d)
    : DroneDecorator(d) {}

void DroneDamageDecorator::update(double dt) {
    if (durability > 0) {
        timeSinceUpdate += dt;

        if (timeSinceUpdate >= UPDATE_INTERVAL) {
            timeSinceUpdate = 0;

            // Get the current magnitude of the wind
            double mag = WeatherControl::getInstance()->getWindVector().magnitude();

            // Set the durability of the drone
            durability -= mag * DAMAGE_MULTIPLIER;

            // If the durability is below 0, crash the drone
            if (durability < 0) {
                std::string message = getName() + " crashed!";
                notifyObservers(message);
                if (removeModel != nullptr) {
                    removeModel->removeEntity(this->getId());
                } else {
                    std::string message = getName() + " failed to remove from sim!";
                    notifyObservers(message);
                }
            }
        }

        sub->update(dt);
    }
}

double DroneDamageDecorator::getSpeed() const { 
    return sub->getSpeed() * (durability / 100.);
}