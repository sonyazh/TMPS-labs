#include "HomeComponent.h"

#include <ostream>
#include <stdexcept>
#include <utility>

Device::Device(std::string name) : name_(std::move(name)) {}

const std::string& Device::name() const {
    return name_;
}

void Device::setPower(bool on) {
    on_ = on;
}

std::string Device::powerStatus() const {
    return on_ ? "On" : "Off";
}

void Device::collectDevices(std::vector<Device*>& devices) {
    devices.push_back(this);
}

IHomeComponent* Device::find(const std::string& name) {
    return name_ == name ? this : nullptr;
}

void Device::display(std::ostream& output, std::size_t indentation) const {
    output << std::string(indentation, ' ') << name_ << " - "
           << powerStatus() << '\n';
}

bool Device::isOn() const {
    return on_;
}

Room::Room(std::string name) : name_(std::move(name)) {}

const std::string& Room::name() const {
    return name_;
}

void Room::add(std::unique_ptr<IHomeComponent> component) {
    if (!component) {
        throw std::invalid_argument("A room cannot contain an empty component.");
    }
    children_.push_back(std::move(component));
}

void Room::setPower(bool on) {
    for (const auto& child : children_) {
        child->setPower(on);
    }
}

std::string Room::powerStatus() const {
    if (children_.empty()) {
        return "Empty";
    }

    bool allOn = true;
    bool allOff = true;
    for (const auto& child : children_) {
        const std::string status = child->powerStatus();
        allOn = allOn && status == "On";
        allOff = allOff && status == "Off";
    }
    if (allOn) {
        return "On";
    }
    return allOff ? "Off" : "Mixed";
}

void Room::collectDevices(std::vector<Device*>& devices) {
    for (const auto& child : children_) {
        child->collectDevices(devices);
    }
}

IHomeComponent* Room::find(const std::string& name) {
    if (name_ == name) {
        return this;
    }
    for (const auto& child : children_) {
        if (IHomeComponent* match = child->find(name)) {
            return match;
        }
    }
    return nullptr;
}

void Room::display(std::ostream& output, std::size_t indentation) const {
    output << std::string(indentation, ' ') << name_ << " - "
           << powerStatus() << '\n';
    for (const auto& child : children_) {
        child->display(output, indentation + 2);
    }
}
