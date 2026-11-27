#include "ConsoleObserver.h"
#include "ConsoleUI.h"
#include "SmartHome.h"

#include <iostream>

int main() {
    SmartHome home;
    ConsoleObserver consoleObserver(std::cout);
    home.addObserver(consoleObserver);

    ConsoleUI console(home, std::cin, std::cout);
    console.run();
    return 0;
}
