#define _USE_MATH_DEFINES
#include "SkyReaper.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"
#include "Drone.h"
#include "Package.h"

#include "PackageEncryptionDecorator.h"


SkyReaper::SkyReaper(const JsonObject& obj) : IEntity(obj) {}

SkyReaper::~SkyReaper() {
  if (movement) delete movement;
}

void SkyReaper::update(double dt) {
    // home position for future return home implementation
    if (homePosition.x == -1){
        homePosition = Vector3(position.x,position.y,position.z);
    }

    if (engaged){
        // if (movement) delete movement;
        if (conflictTimer < 50.0){
            conflictTimer += .1;
            return;
        }
        //rand
        std::cout << "First it\n";
        if (!(targetDrone->getPackage())){
            std::cout << "No, package listed\n";
        }
        auto *encrypted = dynamic_cast<PackageEncryptionDecorator *>(targetDrone->getPackage());
        // Package *p = targetDrone->getPackage();
        // PackageEncryptionDecorator* encrypted = dynamic_cast<PackageEncryptionDecorator*>(targetDrone->getPackage());
        if (!encrypted) {
            std::cout << "SkyReaper failed to cast Package to EncryptedPackage\n";
        }
        int crackChance = 0;
        crackChance = encrypted->getCrackChance();
        std::cout << crackChance << "\n";
        bool cracked = (rand() % 100) < crackChance;
        // either remove package or add package to escaped packages and notify system
        if (cracked){
            // notify the drone that the delivery failed
            targetDrone->conflictEnded = true;
            targetDrone->losePackage = true;
        }
        else{
            // add to escaped
            targetDrone->conflictEnded = true;
            targetDrone->losePackage = true;
            escapedPackages.push_back(encrypted);
        }
        conflictTimer = 0.0;
        engaged = false;
        targetDrone = nullptr;
    }
    else if (movement && !movement->isCompleted()){
        movement->move(this, dt); 
    }
    else{
        chasing = false;
    }
}

void SkyReaper::notifyWithSender(const std::string& message, IEntity* sender) const{
    Drone* publisherDrone = dynamic_cast<Drone*>(sender);
    if (!publisherDrone) return;
    if (!publisherDrone->getPackage()) return;
    if (publisherDrone->losePackage) return;

    Vector3 droneTargetCoords = Vector3(publisherDrone->getPosition());
    // adjust for drone height so SkyReaper is above it because that looks cool
    // std::cout << std::to_string(droneTargetCoords.x) << "\n";
    Vector3 equalYHomePosition = Vector3(position.x, droneTargetCoords.y, position.z);
    Package* publisherPackage = publisherDrone->getPackage();

    // check to make sure the drone doesn't carry a package that failed to be decrypted
    for (Package* p : escapedPackages){
        if (publisherPackage == p){
            return;
        }
    }
    // if drone has a package, is within radius, is either the target drone or there is no target drone
    if (publisherDrone->pickedUp && droneTargetCoords.dist(equalYHomePosition) <= radius && 
    (!targetDrone|| publisherDrone->getName() == targetDrone->getName())){

        // set target drone
        if (!targetDrone){
            targetDrone = publisherDrone;
        }

        if (!chasing) {
            droneTargetCoords.y = homePosition.y;
            if (movement) delete movement;
            movement = new BeelineStrategy(position, droneTargetCoords);
            chasing = true; 
        }

        if (droneTargetCoords.dist(equalYHomePosition) <= 10.0){
            //caught drone
            engaged = true;
            publisherDrone->engaged = true;
        }
    }
}

void SkyReaper::notify(const std::string& message) const {
    return;
}