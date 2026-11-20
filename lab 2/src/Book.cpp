#include "Book.h"

#include <stdexcept>
#include <utility>

Book LoanableBookFactory::create(int id, const std::string& title) const {
    return {id, title, true, false};
}

Book ReferenceBookFactory::create(int id, const std::string& title) const {
    return {id, title, true, true};
}

BookBuilder& BookBuilder::setTitle(std::string title) {
    title_ = std::move(title);
    return *this;
}

BookBuilder& BookBuilder::setReferenceOnly(bool referenceOnly) {
    referenceOnly_ = referenceOnly;
    return *this;
}

Book BookBuilder::build(int id) const {
    if (title_.empty()) {
        throw std::invalid_argument("A title cannot be empty.");
    }
    return {id, title_, true, referenceOnly_};
}

BookPrototype::BookPrototype(Book book) : book_(std::move(book)) {}

std::unique_ptr<BookPrototype> BookPrototype::clone() const {
    return std::make_unique<BookPrototype>(*this);
}

Book& BookPrototype::book() {
    return book_;
}
