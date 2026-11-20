#pragma once

#include "LibraryObserver.h"

class ConsoleActivityObserver : public ILibraryObserver {
public:
    void onLibraryEvent(const LibraryEvent& event) override;
};
