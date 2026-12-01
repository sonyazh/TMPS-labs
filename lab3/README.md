# Smart Home Simulator — Lab 3

A standalone C++17 console application for controlling a small smart home.
It demonstrates three behavioral patterns—State, Command, and Observer—and
uses the Composite structure from Lab 2 to group devices into rooms.

## Build and run

From this directory, compile with a C++17 compiler:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src\Command.cpp src\ConsoleObserver.cpp src\HomeComponent.cpp src\HomeObserver.cpp src\HomeState.cpp src\SmartHome.cpp src\ConsoleUI.cpp src\main.cpp -o smart_home.exe
.\smart_home.exe
```

if no success, do this:

```powershell
& "C:\msys64\ucrt64\bin\g++.exe" -std=c++17 -Wall -Wextra -pedantic -Iinclude src\Command.cpp src\ConsoleObserver.cpp src\HomeComponent.cpp src\HomeObserver.cpp src\HomeState.cpp src\SmartHome.cpp tests\test_main.cpp -o smart_home_tests.exe
```

then ```.smart_home.exe```.

The app's menu can display the home tree, change modes, simulate motion,
control a room or device, and undo or redo a device action. To see the patterns
interact, switch to Away mode and simulate motion; the alarm and porch light
turn on, and subscribed observers print events. Switch to Home or Sleep and
simulate motion again to see the response change at runtime.

## Run tests

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src\Command.cpp src\ConsoleObserver.cpp src\HomeComponent.cpp src\HomeObserver.cpp src\HomeState.cpp src\SmartHome.cpp tests\test_main.cpp -o smart_home_tests.exe
.\smart_home_tests.exe
```

The tests cover command undo/redo, mode-specific motion behavior, observer
subscriptions, and composite room behavior.

## Project layout

- `include/` and `src/`: domain types, pattern implementations, and console UI.
- `tests/test_main.cpp`: dependency-free test executable.
- `REPORT.md`: pattern explanations, UML, source references, and test results.
