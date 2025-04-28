#include "WeatherControl.h"

WeatherControl* WeatherControl::getInstance() {
    if (instance == nullptr) {
        instance = new WeatherControl();
    }

    return instance;
}
