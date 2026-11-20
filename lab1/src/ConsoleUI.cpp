#include "ConsoleUI.h"

#include "Book.h"

#include <algorithm>
#include <charconv>
#include <iostream>
#include <memory>
#include <system_error>

ConsoleUI::ConsoleUI(LibraryService& library) : library_(library) {}

void ConsoleUI::run() {
    std::cout << "Library Management System - Lab 2\n";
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
            buildBook();
        } else if (choice == "7") {
            cloneBook();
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
                 "5. Add a book (Factory Method)\n"
                 "6. Build a book\n"
                 "7. Clone an existing book\n"
                 "0. Exit\n";
}

std::string ConsoleUI::readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string input;
    std::getline(std::cin, input);
    return input;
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

bool ConsoleUI::readReferenceOnly() {
    while (true) {
        const std::string answer = readLine("Reference only? (y/n): ");
        if (answer == "y" || answer == "Y") {
            return true;
        }
        if (answer == "n" || answer == "N") {
            return false;
        }
        std::cout << "Enter y or n.\n";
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
                  << (book.referenceOnly ? " (Reference only)" : "") << '\n';
    }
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
    const bool referenceOnly = readReferenceOnly();
    const int id = library_.addBook(title, referenceOnly);
    std::cout << "Book added with ID " << id << ".\n";
}

void ConsoleUI::buildBook() {
    const std::string title = readLine("Book title: ");
    if (title.empty()) {
        std::cout << "A title cannot be empty.\n";
        return;
    }

    BookBuilder builder;
    builder.setTitle(title).setReferenceOnly(readReferenceOnly());
    const int id = library_.addBook(builder);
    std::cout << "Built book added with ID " << id << ".\n";
}

void ConsoleUI::cloneBook() {
    const std::vector<Book> books = library_.listBooks();
    printBooks(books);
    if (books.empty()) {
        return;
    }

    const int sourceId = readId();
    const auto source = std::find_if(
        books.begin(), books.end(),
        [sourceId](const Book& book) { return book.id == sourceId; });
    if (source == books.end()) {
        std::cout << "No book found with that ID.\n";
        return;
    }

    BookPrototype prototype(*source);
    std::unique_ptr<BookPrototype> clonedBook = prototype.clone();
    const std::string title = readLine("Title for the cloned book: ");
    if (title.empty()) {
        std::cout << "A title cannot be empty.\n";
        return;
    }
    clonedBook->book().title = title;
    const int id = library_.addBook(clonedBook->book());
    std::cout << "Cloned book added with ID " << id << ".\n";
}
