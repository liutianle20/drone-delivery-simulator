#define _USE_MATH_DEFINES
#include "SkyReaper.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"
#include "DataCollection.h"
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
        if (conflictTimer < 50.0){
            conflictTimer += .1;
            return;
        }
        if (!(targetDrone->getPackage())){
            std::cout << "No, package listed\n";
            return;
        }
        auto *encrypted = dynamic_cast<PackageEncryptionDecorator *>(targetDrone->getPackage());
        if (!encrypted) {
            std::cout << "SkyReaper failed to cast Package to EncryptedPackage\n";
            return;
        }
        int crackChance = 0;
        crackChance = encrypted->getCrackChance();
        bool cracked = (rand() % 100) < crackChance;
        // either remove package or add package to escaped packages and notify system
        if (cracked){
            // notify the drone that the delivery failed
            targetDrone->conflictEnded = true;
            targetDrone->losePackage = true;
            DataCollection::GetInstance()->SkyReaperPackageCracked();
        }
        else{
            // add to escaped
            targetDrone->conflictEnded = true;
            targetDrone->losePackage = false;
            escapedPackages.push_back(encrypted);
            DataCollection::GetInstance()->SkyReaperPackageEscaped();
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
        // return to home after done chasing
        if (abs(position.x - homePosition.x) > 10.0){
            if (movement) delete movement;
            movement = new BeelineStrategy(position, homePosition);
        }
    }
}

void SkyReaper::notifyWithSender(const std::string& message, IEntity* sender) const{
    Drone* publisherDrone = dynamic_cast<Drone*>(sender);
    if (!publisherDrone) return;
    if (!publisherDrone->getPackage()) return;
    if (publisherDrone->losePackage) return;

    Vector3 droneTargetCoords = Vector3(publisherDrone->getPosition());
    // adjust for drone height so SkyReaper is above it because that looks cool
    Vector3 equalYHomePosition = Vector3(position.x, droneTargetCoords.y, position.z);
    Package* publisherPackage = publisherDrone->getPackage();

    // check to make sure the drone doesn't carry a package that failed to be decrypted (i.g. its safe)
    for (Package* p : escapedPackages){
        if (publisherPackage == p){
            return;
        }
    }
    // if within range
    bool inRange = droneTargetCoords.dist(equalYHomePosition) <= radius;
    // if no current target drone or matching target drone and notifier
    bool sameTarget = !targetDrone || publisherDrone->getName() == targetDrone->getName();
    // if skyreaper isn't currently engaged, the drone has a package and other conditionals 
    bool validToEngage = !engaged && publisherDrone->pickedUp && inRange && sameTarget;
    if (validToEngage){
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
            conflictTimer = 0.0;
        }
    }
}

void SkyReaper::notify(const std::string& message) const {
    return;
}