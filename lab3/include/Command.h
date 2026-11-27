#pragma once

#include "HomeComponent.h"

#include <memory>
#include <string>
#include <vector>

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
    virtual void undo() = 0;
    virtual const std::string& description() const = 0;
};

class SetPowerCommand final : public ICommand {
public:
    SetPowerCommand(IHomeComponent& target, bool powerOn);

    void execute() override;
    void undo() override;
    const std::string& description() const override;

private:
    IHomeComponent& target_;
    bool powerOn_;
    bool captured_ = false;
    std::string description_;
    std::vector<std::pair<Device*, bool>> previousStates_;
};

class CommandInvoker {
public:
    void execute(std::unique_ptr<ICommand> command);
    bool undo();
    bool redo();

private:
    std::vector<std::unique_ptr<ICommand>> undoStack_;
    std::vector<std::unique_ptr<ICommand>> redoStack_;
};
