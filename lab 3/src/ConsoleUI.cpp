#include "ConsoleUI.h"

#include "CatalogComponent.h"

#include <charconv>
#include <iostream>
#include <map>
#include <memory>
#include <system_error>
#include <utility>

ConsoleUI::ConsoleUI(LibraryService& library) : library_(library) {}

void ConsoleUI::run() {
    std::cout << "Library Management System - Lab 3\n";
    bool running = true;
    while (running) {
        printMenu();
        const std::string choice = readLine("Choose an option: ");
        if (choice == "1") {
            printBooks(library_.listBooks());
        } else if (choice == "2") {
            searchBooks();
        } else if (choice == "3") {
            std::cout << library_.borrowBook(readId()) << '\n';
        } else if (choice == "4") {
            std::cout << library_.returnBook(readId()) << '\n';
        } else if (choice == "5") {
            addBook();
        } else if (choice == "6") {
            printCatalogTree(library_.listBooks());
        } else if (choice == "0") {
            running = false;
        } else {
            std::cout << "Please choose a listed option.\n";
        }
    }
    std::cout << "Goodbye.\n";
}

void ConsoleUI::printMenu() {
    std::cout << "\n1. List books\n"
                 "2. Search by title\n"
                 "3. Borrow a book\n"
                 "4. Return a book\n"
                 "5. Add a book\n"
                 "6. Browse catalogue by category\n"
                 "0. Exit\n";
}

std::string ConsoleUI::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}

bool ConsoleUI::parseId(const std::string& input, int& id) {
    const char* begin = input.data();
    const char* end = begin + input.size();
    const auto result = std::from_chars(begin, end, id);
    return result.ec == std::errc{} && result.ptr == end && id > 0;
}

int ConsoleUI::readId() {
    while (true) {
        const std::string input = readLine("Book ID: ");
        int id = 0;
        if (parseId(input, id)) {
            return id;
        }
        std::cout << "Enter a positive whole-number ID.\n";
    }
}

void ConsoleUI::printBooks(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "No books found.\n";
        return;
    }
    for (const Book& book : books) {
        std::cout << '[' << book.id << "] " << book.title << " - "
                  << (book.available ? "Available" : "Borrowed")
                  << (book.referenceOnly ? " (Reference only)" : "")
                  << " [" << book.category << "]\n";
    }
}

void ConsoleUI::printCatalogTree(const std::vector<Book>& books) {
    if (books.empty()) {
        std::cout << "No books found.\n";
        return;
    }

    CatalogSection root("Library catalogue");
    std::map<std::string, CatalogSection*> sections;
    for (const Book& book : books) {
        auto section = sections.find(book.category);
        if (section == sections.end()) {
            auto newSection = std::make_unique<CatalogSection>(book.category);
            CatalogSection* sectionPointer = newSection.get();
            root.add(std::move(newSection));
            section = sections.emplace(book.category, sectionPointer).first;
        }
        section->second->add(std::make_unique<BookLeaf>(book));
    }
    root.display(0);
}

void ConsoleUI::searchBooks() const {
    const std::string query = readLine("Title to search for: ");
    printBooks(library_.searchBooks(query));
}

void ConsoleUI::addBook() {
    const std::string title = readLine("Book title: ");
    if (title.empty()) {
        std::cout << "A title cannot be empty.\n";
        return;
    }
    const std::string answer = readLine("Reference only? (y/n): ");
    if (answer != "y" && answer != "Y" && answer != "n" && answer != "N") {
        std::cout << "Enter y or n.\n";
        return;
    }
    const std::string category = readLine("Category: ");
    if (category.empty()) {
        std::cout << "A category cannot be empty.\n";
        return;
    }
    const int id = library_.addBook(title, answer == "y" || answer == "Y",
                                    category);
    std::cout << "Book added with ID " << id << ".\n";
}
