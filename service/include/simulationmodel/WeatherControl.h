#ifndef WEATHER_CONTROL_H
#define WEATHER_CONTROL_H

#include <vector>

#include "math/vector3.h"

/**
 * @class WeatherControl
 * @brief Represents the wind in a physical system.
 * 
 * The WeatherControl class manages the wind in the simulation,
 * updating it once a second and providing the current wind
 * vector to any subscribing entities via a singleton model.
 */
class WeatherControl {
    public:
        /**
         * @brief Get the set up instance of the WeatherControl
         * class. Creates the instance if it does not already
         * exist. 
         */
        static WeatherControl* getInstance();

        /**
         * @brief Update the wind in the simulation. Only runs
         * the update once the time accumulator has hit the interval.
         * @param dt Time since the last time update was called.
         */
        void update(double dt);

        /**
         * @brief Gets the current wind vector of the simulation.
         */
        Vector3 getWindVector() { return windVector; };
    private:
        WeatherControl();
        static WeatherControl* instance;
        double timeSinceUpdate = 0;
        double updateInterval = 1;
        Vector3 windVector = {0, 0, 0};
};

#endif