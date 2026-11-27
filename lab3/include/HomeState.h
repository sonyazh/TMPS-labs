#pragma once

#include <string>
#include <vector>

struct DeviceAction {
    std::string targetName;
    bool powerOn;
};

class IHomeState {
public:
    virtual ~IHomeState() = default;
    virtual std::string name() const = 0;
    virtual std::vector<DeviceAction> onMotionDetected() const = 0;
};

class HomeState final : public IHomeState {
public:
    std::string name() const override;
    std::vector<DeviceAction> onMotionDetected() const override;
};

class AwayState final : public IHomeState {
public:
    std::string name() const override;
    std::vector<DeviceAction> onMotionDetected() const override;
};

class SleepState final : public IHomeState {
public:
    std::string name() const override;
    std::vector<DeviceAction> onMotionDetected() const override;
};
