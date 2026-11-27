#pragma once

#include "HomeObserver.h"

#include <iosfwd>

class ConsoleObserver final : public IHomeObserver {
public:
    explicit ConsoleObserver(std::ostream& output);
    void onHomeEvent(const HomeEvent& event) override;

private:
    std::ostream& output_;
};
