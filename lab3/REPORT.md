# Laboratory Work No. 3 — Behavioral Design Patterns

## Domain

The Smart Home Simulator controls devices grouped into rooms. A user can select
Home, Away, or Sleep mode, simulate motion, manually control a device or room,
and undo or redo the most recent power action. This domain makes mode-dependent
automation and event notifications visible during a short console
demonstration.

The project is standalone and does not reuse the library domain. It carries
forward the Composite structure from Lab 2: one component abstraction is
implemented by individual devices and room groups. The Lab 2 implementation
remains unchanged; see [`CatalogComponent.h`](../lab2/include/CatalogComponent.h).

## State

### Roles and implementation

- `IHomeState` is the state abstraction.
- `HomeState`, `AwayState`, and `SleepState` are concrete states.
- `SmartHome` is the context and delegates motion handling to its current
  state.
- `DeviceAction` describes the commands that the state asks the context to
  perform.

When motion is detected, the active state supplies different device actions.
The user can change state while the program is running, so the same sensor
event has different effects without changing the context.

```cpp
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
```

Source: [`HomeState.cpp`](src/HomeState.cpp), [`SmartHome.cpp`](src/SmartHome.cpp).

### Tests

- `Home and Away states react differently to motion` — **PASS**
- `Sleep state applies its own motion response` — **PASS**

## Command

### Roles and implementation

- `ICommand` defines execution and undo.
- `SetPowerCommand` stores the affected component and its prior leaf-device
  power states.
- `CommandInvoker` keeps undo and redo stacks.
- `SmartHome` creates a command for manual controls and automated state
  responses.

The command records initial values on its first execution. Undo restores those
values; redo executes the same command again. A new command clears the redo
history.

```cpp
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
```

Source: [`Command.h`](include/Command.h), [`Command.cpp`](src/Command.cpp).

### Tests

- `Command undo restores prior device states` — **PASS**
- `Command redo reapplies and clears redo history` — **PASS**

## Observer

### Roles and implementation

- `IHomeObserver` is the observer interface.
- `EventBus` maintains a dynamic subscriber list.
- `ConsoleObserver` displays events.
- `SmartHome` publishes mode changes, motion detection, and device actions.

Subscribers can be added or removed while running. Duplicate registrations are
ignored, and only registered observers receive a published event.

```cpp
void EventBus::subscribe(IHomeObserver& observer) {
    if (std::find(observers_.begin(), observers_.end(), &observer) ==
        observers_.end()) {
        observers_.push_back(&observer);
    }
}

bool EventBus::unsubscribe(IHomeObserver& observer) {
    const auto observerIt =
        std::find(observers_.begin(), observers_.end(), &observer);
    if (observerIt == observers_.end()) {
        return false;
    }
    observers_.erase(observerIt);
    return true;
}
```

Source: [`HomeObserver.h`](include/HomeObserver.h),
[`HomeObserver.cpp`](src/HomeObserver.cpp),
[`ConsoleObserver.cpp`](src/ConsoleObserver.cpp).

### Tests

- `Observer notifies subscribers only` — **PASS**
- `Observer supports unsubscribe and duplicate prevention` — **PASS**

## Pattern interaction and Composite reuse

When motion is detected, `SmartHome` asks its current `IHomeState` for actions.
It performs each action as a `SetPowerCommand`, then publishes an event through
`EventBus`. This path combines State, Command, and Observer: the state selects
the behavior, commands apply it, and observers report it.

The room/device tree reuses the Composite structure from Lab 2. A room can
contain devices or other rooms and supports the same power/display operations
as a device. Commands can target either a leaf device or a whole room; undo
restores each device's previous state, including mixed room states.

## UML

```mermaid
classDiagram
    class IHomeState {
        <<interface>>
        +name() string
        +onMotionDetected() vector~DeviceAction~
    }
    class HomeState
    class AwayState
    class SleepState
    IHomeState <|.. HomeState
    IHomeState <|.. AwayState
    IHomeState <|.. SleepState
    SmartHome o-- IHomeState : current state
    SmartHome --> CommandInvoker
    SmartHome --> EventBus

    class ICommand {
        <<interface>>
        +execute()
        +undo()
    }
    class SetPowerCommand
    class CommandInvoker
    ICommand <|.. SetPowerCommand
    CommandInvoker o-- ICommand
    SetPowerCommand --> IHomeComponent : target

    class IHomeObserver {
        <<interface>>
        +onHomeEvent(event)
    }
    class ConsoleObserver
    class EventBus
    IHomeObserver <|.. ConsoleObserver
    EventBus o-- IHomeObserver : subscribers

    class IHomeComponent {
        <<interface>>
        +setPower(on)
        +display(output, indentation)
    }
    class Device
    class Room
    IHomeComponent <|.. Device
    IHomeComponent <|.. Room
    Room o-- IHomeComponent : children
```

## Test summary

The dependency-free test executable runs eight tests: two each for Command,
State, and Observer, plus two for Composite behavior. Tests verify undo/redo,
mode-dependent actions, subscriber selection and removal, group control, and
restoration of mixed device states.

## Conclusion

The main design challenge was supporting undo for a room command when its
devices had different starting states. The command therefore snapshots every
leaf device instead of storing one room-level on/off flag. Keeping the
automation policy in state objects also makes additional modes possible
without changing `SmartHome`; new states implement `IHomeState`.
