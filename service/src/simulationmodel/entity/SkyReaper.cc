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

}

void SkyReaper::notify(const std::string& message) const {
    std::cout << "SkyReaper hears: " << message << std::endl;
}