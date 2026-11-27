#include "SmartHome.h"

#include <memory>
#include <stdexcept>
#include <utility>

SmartHome::SmartHome() : home_("Home"), state_(std::make_unique<HomeState>()) {
    auto livingRoom = std::make_unique<Room>("Living room");
    livingRoom->add(std::make_unique<Device>("Living room light"));
    livingRoom->add(std::make_unique<Device>("Television"));
    home_.add(std::move(livingRoom));

    auto bedroom = std::make_unique<Room>("Bedroom");
    bedroom->add(std::make_unique<Device>("Bedside lamp"));
    home_.add(std::move(bedroom));

    auto entry = std::make_unique<Room>("Entry");
    entry->add(std::make_unique<Device>("Hallway light"));
    entry->add(std::make_unique<Device>("Porch light"));
    entry->add(std::make_unique<Device>("Alarm"));
    home_.add(std::move(entry));
}

void SmartHome::addObserver(IHomeObserver& observer) {
    events_.subscribe(observer);
}

bool SmartHome::removeObserver(IHomeObserver& observer) {
    return events_.unsubscribe(observer);
}

void SmartHome::setMode(std::unique_ptr<IHomeState> state) {
    if (!state) {
        throw std::invalid_argument("A home mode cannot be empty.");
    }
    state_ = std::move(state);
    events_.publish({"Mode changed to " + state_->name() + "."});
}

std::string SmartHome::currentMode() const {
    return state_->name();
}

void SmartHome::detectMotion() {
    events_.publish({"Motion detected while in " + state_->name() + " mode."});
    for (const DeviceAction& action : state_->onMotionDetected()) {
        runAction(action);
    }
}

void SmartHome::setPower(const std::string& componentName, bool on) {
    IHomeComponent& component = findComponent(componentName);
    commands_.execute(std::make_unique<SetPowerCommand>(component, on));
    events_.publish({component.name() +
                     (on ? " switched on." : " switched off.")});
}

std::string SmartHome::componentPowerStatus(const std::string& componentName) {
    return findComponent(componentName).powerStatus();
}

bool SmartHome::undo() {
    if (!commands_.undo()) {
        return false;
    }
    events_.publish({"The previous device action was undone."});
    return true;
}

bool SmartHome::redo() {
    if (!commands_.redo()) {
        return false;
    }
    events_.publish({"The previous device action was redone."});
    return true;
}

void SmartHome::display(std::ostream& output) const {
    home_.display(output, 0);
}

IHomeComponent& SmartHome::findComponent(const std::string& name) {
    IHomeComponent* component = home_.find(name);
    if (!component) {
        throw std::invalid_argument("No room or device named '" + name + "'.");
    }
    return *component;
}

void SmartHome::runAction(const DeviceAction& action) {
    setPower(action.targetName, action.powerOn);
}
