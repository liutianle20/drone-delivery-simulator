#define _USE_MATH_DEFINES
#include "SkyReaper.h"

#include <cmath>
#include <limits>

#include "BeelineStrategy.h"

SkyReaper::SkyReaper(const JsonObject& obj) : IEntity(obj) {}

SkyReaper::~SkyReaper() {
  if (movement) delete movement;
}

void SkyReaper::update(double dt) {
    //observe if not engaged and move towards publisher within radius of home
    if (homePosition.x == -1){
        homePosition = Vector3(position.x,position.y,position.z);
    }
    if (movement && !movement->isCompleted()){
        movement->move(this, dt); 
    }
    else{
        chasing = false;
    }
    // if (movement){
    //     movement->move(this, dt); 
    // }
}

void SkyReaper::notify(const std::string& message) const {
    if (message.size() < 23 || message.substr(0,23) != "SkyReaperProximityAlert") {
        return;
    }
    //extract coordinates
    size_t start = message.find('[');
    size_t end = message.find(']');
    std::string coords = message.substr(start + 1, end - start - 1); 
    size_t comma1 = coords.find(',');
    size_t comma2 = coords.find(',', comma1 + 1);
    double x = std::stod(coords.substr(0, comma1));
    double y = std::stod(coords.substr(comma1 + 1, comma2 - comma1 - 1));
    double z = std::stod(coords.substr(comma2 + 1));

    Vector3 droneTargetCoords = Vector3(x, y, z);
    // adjust for drone height so SkyReaper is above it because that looks cool
    Vector3 equalYHomePosition = Vector3(position.x, y, position.z);

    if (droneTargetCoords.dist(equalYHomePosition) <= radius){
        //set target
        // if (movement) {
        //     delete movement;
        //     movement = nullptr;
        // }
        if (!chasing) {
            droneTargetCoords.y = homePosition.y;
            if (movement) delete movement;
            movement = new BeelineStrategy(position, droneTargetCoords);
            chasing = true; 
        }
    }

    
}