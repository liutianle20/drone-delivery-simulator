#include "DroneDamageDecorator.h"

DroneDamageDecorator::DroneDamageDecorator(Drone* d)
    : DroneDecorator(d) {}

void DroneDamageDecorator::update(double dt) {
    sub->update(dt);
}

double DroneDamageDecorator::getSpeed() const { 
    return sub->getSpeed() * (durability / 100.);
}