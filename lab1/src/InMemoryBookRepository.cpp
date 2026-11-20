#include "InMemoryBookRepository.h"

#include <algorithm>

InMemoryBookRepository::InMemoryBookRepository() {
    const LoanableBookFactory loanableFactory;
    const ReferenceBookFactory referenceFactory;
    books_ = {loanableFactory.create(1, "The Hobbit"),
              loanableFactory.create(2, "Clean Code"),
              referenceFactory.create(3, "Oxford English Dictionary")};
}

std::vector<Book> InMemoryBookRepository::getAll() const {
    return books_;
}

std::optional<Book> InMemoryBookRepository::findById(int id) const {
    const auto book = std::find_if(books_.begin(), books_.end(),
                                   [id](const Book& item) { return item.id == id; });
    if (book == books_.end()) {
        return std::nullopt;
    }
    return *book;
}

void InMemoryBookRepository::add(const Book& book) {
    books_.push_back(book);
}

bool InMemoryBookRepository::update(const Book& updatedBook) {
    const auto book = std::find_if(books_.begin(), books_.end(),
                                   [&updatedBook](const Book& item) {
                                       return item.id == updatedBook.id;
                                   });
    if (book == books_.end()) {
        return false;
    }
    *book = updatedBook;
    return true;
}
