#pragma once

#include "Book.h"

#include <string>

struct LibraryEvent {
    std::string action;
    Book book;
};

class ILibraryObserver {
public:
    virtual ~ILibraryObserver() = default;
    virtual void onLibraryEvent(const LibraryEvent& event) = 0;
};
