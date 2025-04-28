#include <random>
#include "WeatherControl.h"

WeatherControl::WeatherControl()
  : timeSinceUpdate(0)
{}

WeatherControl* WeatherControl::instance = nullptr;

WeatherControl* WeatherControl::getInstance() {
    if (instance == nullptr) {
        instance = new WeatherControl();
    }

    return instance;
}

void WeatherControl::update(double dt) {
    timeSinceUpdate += dt;

    if (timeSinceUpdate >= updateInterval) {
        timeSinceUpdate = 0;

        double sigma = 10;

        // Random number generator
        std::random_device rd;
        std::mt19937 gen(rd());
        std::normal_distribution<double> dist(0.0, sigma);

        double deltaX = dist(gen);
        double deltaZ = dist(gen);

        // Update the wind vector
        windVector = windVector + Vector3(deltaX, 0, deltaZ);

        // Bound wind vector
        if (windVector.magnitude() > 200) {
            windVector = windVector * (200 / windVector.magnitude());
        }
    }
}