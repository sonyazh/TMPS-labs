#include "ConsoleUI.h"

#include <iostream>
#include <memory>
#include <string>

ConsoleUI::ConsoleUI(SmartHome& home, std::istream& input,
                     std::ostream& output)
    : home_(home), input_(input), output_(output) {}

void ConsoleUI::run() {
    output_ << "Smart Home Simulator\n";
    std::string choice;
    while (true) {
        printMenu();
        if (!readLine("Choose an option: ", choice) || choice == "0") {
            break;
        }
        try {
            if (choice == "1") {
                home_.display(output_);
            } else if (choice == "2") {
                changeMode();
            } else if (choice == "3") {
                home_.detectMotion();
            } else if (choice == "4") {
                controlDevice();
            } else if (choice == "5") {
                output_ << (home_.undo() ? "Action undone.\n"
                                         : "There is no action to undo.\n");
            } else if (choice == "6") {
                output_ << (home_.redo() ? "Action redone.\n"
                                         : "There is no action to redo.\n");
            } else {
                output_ << "Please choose a listed option.\n";
            }
        } catch (const std::exception& error) {
            output_ << "Operation failed: " << error.what() << '\n';
        }
    }
    output_ << "Goodbye.\n";
}

void ConsoleUI::printMenu() const {
    output_ << "\nCurrent mode: " << home_.currentMode() << "\n"
                "1. Show rooms and devices\n"
                "2. Change mode (Home / Away / Sleep)\n"
                "3. Simulate motion sensor\n"
                "4. Set room or device power\n"
                "5. Undo last device action\n"
                "6. Redo last undone action\n"
                "0. Exit\n";
}

void ConsoleUI::changeMode() {
    std::string choice;
    if (!readLine("Mode (1 Home, 2 Away, 3 Sleep): ", choice)) {
        return;
    }
    if (choice == "1") {
        home_.setMode(std::make_unique<HomeState>());
    } else if (choice == "2") {
        home_.setMode(std::make_unique<AwayState>());
    } else if (choice == "3") {
        home_.setMode(std::make_unique<SleepState>());
    } else {
        output_ << "Unknown mode.\n";
    }
}

void ConsoleUI::controlDevice() {
    std::string name;
    std::string answer;
    if (!readLine("Room or device name (see option 1): ", name) ||
        !readLine("Turn on? (y/n): ", answer)) {
        return;
    }
    if (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
        output_ << "Enter y or n.\n";
        return;
    }
    home_.setPower(name, answer == "y" || answer == "Y");
}

bool ConsoleUI::readLine(const std::string& prompt, std::string& value) {
    output_ << prompt;
    return static_cast<bool>(std::getline(input_, value));
}
