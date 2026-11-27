#pragma once

#include "SmartHome.h"

#include <iosfwd>
#include <string>

class ConsoleUI {
public:
    ConsoleUI(SmartHome& home, std::istream& input, std::ostream& output);
    void run();

private:
    void printMenu() const;
    void changeMode();
    void controlDevice();
    bool readLine(const std::string& prompt, std::string& value);

    SmartHome& home_;
    std::istream& input_;
    std::ostream& output_;
};
