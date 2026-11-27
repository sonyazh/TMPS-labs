#pragma once

#include <string>
#include <vector>

struct HomeEvent {
    std::string message;
};

class IHomeObserver {
public:
    virtual ~IHomeObserver() = default;
    virtual void onHomeEvent(const HomeEvent& event) = 0;
};

class EventBus {
public:
    void subscribe(IHomeObserver& observer);
    bool unsubscribe(IHomeObserver& observer);
    void publish(const HomeEvent& event) const;

private:
    std::vector<IHomeObserver*> observers_;
};
