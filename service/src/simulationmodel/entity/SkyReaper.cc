#define _USE_MATH_DEFINES
#include "SkyReaper.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"
#include "Drone.h"
#include "Package.h"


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
        if (conflictTimer < 100.0){
            conflictTimer += .1;
            return;
        }
        targetDrone->engaged = false;
        conflictTimer = 0.0;
        engaged = false;

        //attempt to decrypt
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

    Vector3 droneTargetCoords = Vector3(publisherDrone->getPosition());
    // adjust for drone height so SkyReaper is above it because that looks cool
    // std::cout << std::to_string(droneTargetCoords.x) << "\n";
    Vector3 equalYHomePosition = Vector3(position.x, droneTargetCoords.y, position.z);
    Package* publisherPackage = publisherDrone->getPackage();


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
    // if (message.size() < 23 || message.substr(0,23) != "SkyReaperProximityAlert") {
    //     return;
    // }
    // //extract drone name
    // size_t nameStart = message.find('-');
    // size_t nameEnd = message.find(',', nameStart + 1);
    // std::string droneName = message.substr(nameStart, nameEnd);

    // if (targetDrone != "" && targetDrone != droneName){
    //     return;
    // }
    // if (targetDrone == ""){
    //     targetDrone = droneName;
    // }

    // //extract coordinates
    // size_t start = message.find('[');
    // size_t end = message.find(']');
    // std::string coords = message.substr(start + 1, end - start - 1); 
    // size_t comma1 = coords.find(',');
    // size_t comma2 = coords.find(',', comma1 + 1);
    // double x = std::stod(coords.substr(0, comma1));
    // double y = std::stod(coords.substr(comma1 + 1, comma2 - comma1 - 1));
    // double z = std::stod(coords.substr(comma2 + 1));

    // Vector3 droneTargetCoords = Vector3(x, y, z);
    // // adjust for drone height so SkyReaper is above it because that looks cool
    // Vector3 equalYHomePosition = Vector3(position.x, y, position.z);

    // if (droneTargetCoords.dist(equalYHomePosition) <= radius){
    //     if (!chasing) {
    //         droneTargetCoords.y = homePosition.y;
    //         if (movement) delete movement;
    //         movement = new BeelineStrategy(position, droneTargetCoords);
    //         chasing = true; 
    //     }

    //     if (droneTargetCoords.dist(equalYHomePosition) <= 10.0){
    //         //caught drone
    //         engaged = true;
    //     }
    // }

    
}