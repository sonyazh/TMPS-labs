#pragma once

#include "Command.h"
#include "HomeObserver.h"
#include "HomeState.h"

#include <iosfwd>
#include <memory>
#include <string>

class SmartHome {
public:
    SmartHome();

    void addObserver(IHomeObserver& observer);
    bool removeObserver(IHomeObserver& observer);
    void setMode(std::unique_ptr<IHomeState> state);
    std::string currentMode() const;
    void detectMotion();
    void setPower(const std::string& componentName, bool on);
    std::string componentPowerStatus(const std::string& componentName);
    bool undo();
    bool redo();
    void display(std::ostream& output) const;

private:
    IHomeComponent& findComponent(const std::string& name);
    void runAction(const DeviceAction& action);

    Room home_;
    std::unique_ptr<IHomeState> state_;
    CommandInvoker commands_;
    EventBus events_;
};
