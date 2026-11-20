#include "ConsoleActivityObserver.h"

#include <iostream>

void ConsoleActivityObserver::onLibraryEvent(const LibraryEvent& event) {
    std::cout << "Activity: \"" << event.book.title << "\" was "
              << event.action << ".\n";
}
