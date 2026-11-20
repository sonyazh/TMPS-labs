#pragma once

#include "LibraryService.h"

#include <string>
#include <vector>

class ConsoleUI {
public:
    explicit ConsoleUI(LibraryService& library);
    void run();

private:
    static void printMenu();
    static std::string readLine(const std::string& prompt);
    static bool parseId(const std::string& input, int& id);
    static int readId();
    static bool readReferenceOnly();
    static void printBooks(const std::vector<Book>& books);
    void searchBooks() const;
    void addBook();
    void buildBook();
    void cloneBook();

    LibraryService& library_;
};
