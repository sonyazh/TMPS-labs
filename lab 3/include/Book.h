#pragma once

#include <string>

struct Book {
    int id;
    std::string title;
    bool available;
    bool referenceOnly;
    std::string category;
};

class BookFactory {
public:
    static Book create(int id, const std::string& title, bool referenceOnly,
                       const std::string& category);
};
