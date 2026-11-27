#include "Command.h"
#include "HomeObserver.h"
#include "HomeState.h"
#include "SmartHome.h"

#include <functional>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace {

void require(bool condition, const std::string& message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

class RecordingObserver final : public IHomeObserver {
public:
    void onHomeEvent(const HomeEvent& event) override {
        messages.push_back(event.message);
    }

    std::vector<std::string> messages;
};

void commandUndoRestoresEveryPreviousDeviceState() {
    Room room("Test room");
    auto first = std::make_unique<Device>("First device");
    Device* firstPointer = first.get();
    auto second = std::make_unique<Device>("Second device");
    Device* secondPointer = second.get();
    firstPointer->setPower(true);
    room.add(std::move(first));
    room.add(std::move(second));

    CommandInvoker invoker;
    invoker.execute(std::make_unique<SetPowerCommand>(room, false));
    require(room.powerStatus() == "Off", "The command should turn the room off.");
    require(invoker.undo(), "Undo should succeed after a command.");
    require(firstPointer->isOn(), "Undo should restore the first device.");
    require(!secondPointer->isOn(), "Undo should restore the second device.");
    require(room.powerStatus() == "Mixed",
            "The original mixed room state should be restored.");
}

void commandRedoReappliesAndNewCommandsClearRedoHistory() {
    Device lamp("Lamp");
    CommandInvoker invoker;
    invoker.execute(std::make_unique<SetPowerCommand>(lamp, true));
    require(invoker.undo(), "The power-on command should be undoable.");
    require(!lamp.isOn(), "Undo should switch the lamp off.");
    require(invoker.redo(), "Redo should reapply the command.");
    require(lamp.isOn(), "Redo should switch the lamp back on.");
    require(invoker.undo(), "The redone command should remain undoable.");
    invoker.execute(std::make_unique<SetPowerCommand>(lamp, false));
    require(!invoker.redo(), "A new command should clear the redo history.");
}

void awayAndHomeModesApplyDifferentMotionActions() {
    SmartHome home;
    home.setMode(std::make_unique<AwayState>());
    home.detectMotion();
    require(home.componentPowerStatus("Alarm") == "On",
            "Away mode should activate the alarm.");
    require(home.componentPowerStatus("Porch light") == "On",
            "Away mode should illuminate the porch.");
    require(home.componentPowerStatus("Hallway light") == "Off",
            "Away mode should not use the home-mode hallway response.");

    home.setMode(std::make_unique<HomeState>());
    home.detectMotion();
    require(home.componentPowerStatus("Hallway light") == "On",
            "Home mode should turn on the hallway light.");
}

void sleepModeUsesItsOwnMotionResponse() {
    SmartHome home;
    home.setPower("Living room light", true);
    home.setMode(std::make_unique<SleepState>());
    home.detectMotion();
    require(home.componentPowerStatus("Hallway light") == "On",
            "Sleep mode should turn on the hallway light.");
    require(home.componentPowerStatus("Living room light") == "Off",
            "Sleep mode should switch off the living room light.");
}

void eventBusNotifiesOnlySubscribedObservers() {
    EventBus events;
    RecordingObserver subscribed;
    RecordingObserver notSubscribed;
    events.subscribe(subscribed);
    events.publish({"Motion detected."});
    require(subscribed.messages.size() == 1,
            "A subscribed observer should receive the event.");
    require(notSubscribed.messages.empty(),
            "An unsubscribed observer should not receive the event.");
}

void eventBusSupportsUnsubscriptionAndAvoidsDuplicateSubscriptions() {
    EventBus events;
    RecordingObserver observer;
    events.subscribe(observer);
    events.subscribe(observer);
    events.publish({"First event."});
    require(observer.messages.size() == 1,
            "Subscribing twice should not duplicate notifications.");
    require(events.unsubscribe(observer), "The observer should unsubscribe.");
    events.publish({"Second event."});
    require(observer.messages.size() == 1,
            "An unsubscribed observer should receive no further events.");
    require(!events.unsubscribe(observer),
            "Removing a missing observer should report no change.");
}

void compositeRoomControlsItsNestedDevices() {
    Room home("Home");
    auto room = std::make_unique<Room>("Living room");
    Room* roomPointer = room.get();
    auto lamp = std::make_unique<Device>("Lamp");
    Device* lampPointer = lamp.get();
    room->add(std::move(lamp));
    home.add(std::move(room));

    home.setPower(true);
    require(lampPointer->isOn(), "A composite should forward power to its leaves.");
    require(home.find("Living room") == roomPointer,
            "Nested components should be searchable by name.");
}

void compositeReportsMixedDeviceState() {
    Room room("Room");
    auto lamp = std::make_unique<Device>("Lamp");
    lamp->setPower(true);
    room.add(std::move(lamp));
    room.add(std::make_unique<Device>("Speaker"));
    require(room.powerStatus() == "Mixed",
            "A room with both on and off devices should report Mixed.");
}

}  // namespace

int main() {
    const std::vector<std::pair<std::string, std::function<void()>>> tests = {
        {"Command undo restores prior device states",
         commandUndoRestoresEveryPreviousDeviceState},
        {"Command redo reapplies and clears redo history",
         commandRedoReappliesAndNewCommandsClearRedoHistory},
        {"Home and Away states react differently to motion",
         awayAndHomeModesApplyDifferentMotionActions},
        {"Sleep state applies its own motion response",
         sleepModeUsesItsOwnMotionResponse},
        {"Observer notifies subscribers only",
         eventBusNotifiesOnlySubscribedObservers},
        {"Observer supports unsubscribe and duplicate prevention",
         eventBusSupportsUnsubscriptionAndAvoidsDuplicateSubscriptions},
        {"Composite controls nested devices",
         compositeRoomControlsItsNestedDevices},
        {"Composite reports mixed device state",
         compositeReportsMixedDeviceState},
    };

    std::size_t failures = 0;
    for (const auto& test : tests) {
        try {
            test.second();
            std::cout << "[PASS] " << test.first << '\n';
        } catch (const std::exception& error) {
            ++failures;
            std::cout << "[FAIL] " << test.first << ": "
                      << error.what() << '\n';
        }
    }

    std::cout << tests.size() - failures << '/' << tests.size()
              << " tests passed.\n";
    return failures == 0 ? 0 : 1;
}
