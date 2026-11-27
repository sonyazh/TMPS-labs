#include "ConsoleObserver.h"

#include <ostream>

ConsoleObserver::ConsoleObserver(std::ostream& output) : output_(output) {}

void ConsoleObserver::onHomeEvent(const HomeEvent& event) {
    output_ << "[Home event] " << event.message << '\n';
}
