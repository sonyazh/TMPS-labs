#include "HomeObserver.h"

#include <algorithm>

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

void EventBus::publish(const HomeEvent& event) const {
    const std::vector<IHomeObserver*> subscribers = observers_;
    for (IHomeObserver* observer : subscribers) {
        observer->onHomeEvent(event);
    }
}
