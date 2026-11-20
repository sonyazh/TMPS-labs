#include "LoggingBookRepository.h"

#include <iostream>
#include <string>

LoggingBookRepository::LoggingBookRepository(IBookRepository& repository)
    : repository_(repository) {}

std::vector<Book> LoggingBookRepository::getAll() const {
    log("list books");
    return repository_.getAll();
}

std::optional<Book> LoggingBookRepository::findById(int id) const {
    log("find book " + std::to_string(id));
    return repository_.findById(id);
}

void LoggingBookRepository::add(const Book& book) {
    log("add book " + std::to_string(book.id));
    repository_.add(book);
}

bool LoggingBookRepository::update(const Book& book) {
    log("update book " + std::to_string(book.id));
    return repository_.update(book);
}

void LoggingBookRepository::log(const std::string& operation) {
    std::cout << "[Repository log] " << operation << '\n';
}
