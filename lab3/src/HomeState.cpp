#include "HomeState.h"

std::string HomeState::name() const {
    return "Home";
}

std::vector<DeviceAction> HomeState::onMotionDetected() const {
    return {{"Hallway light", true}};
}

std::string AwayState::name() const {
    return "Away";
}

std::vector<DeviceAction> AwayState::onMotionDetected() const {
    return {{"Alarm", true}, {"Porch light", true}};
}

std::string SleepState::name() const {
    return "Sleep";
}

std::vector<DeviceAction> SleepState::onMotionDetected() const {
    return {{"Hallway light", true}, {"Living room light", false}};
}
