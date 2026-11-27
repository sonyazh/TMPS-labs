#include "Command.h"

#include <stdexcept>
#include <utility>

SetPowerCommand::SetPowerCommand(IHomeComponent& target, bool powerOn)
    : target_(target), powerOn_(powerOn),
      description_("Set " + target.name() +
                   (powerOn ? " power on" : " power off")) {}

void SetPowerCommand::execute() {
    if (!captured_) {
        std::vector<Device*> devices;
        target_.collectDevices(devices);
        if (devices.empty()) {
            throw std::logic_error("Cannot change power on an empty room.");
        }
        for (Device* device : devices) {
            previousStates_.emplace_back(device, device->isOn());
        }
        captured_ = true;
    }
    target_.setPower(powerOn_);
}

void SetPowerCommand::undo() {
    if (!captured_) {
        throw std::logic_error("Cannot undo a command that has not run.");
    }
    for (const auto& previous : previousStates_) {
        previous.first->setPower(previous.second);
    }
}

const std::string& SetPowerCommand::description() const {
    return description_;
}

void CommandInvoker::execute(std::unique_ptr<ICommand> command) {
    if (!command) {
        throw std::invalid_argument("Cannot execute an empty command.");
    }
    command->execute();
    undoStack_.push_back(std::move(command));
    redoStack_.clear();
}

bool CommandInvoker::undo() {
    if (undoStack_.empty()) {
        return false;
    }
    std::unique_ptr<ICommand> command = std::move(undoStack_.back());
    undoStack_.pop_back();
    command->undo();
    redoStack_.push_back(std::move(command));
    return true;
}

bool CommandInvoker::redo() {
    if (redoStack_.empty()) {
        return false;
    }
    std::unique_ptr<ICommand> command = std::move(redoStack_.back());
    redoStack_.pop_back();
    command->execute();
    undoStack_.push_back(std::move(command));
    return true;
}
