#include "LibraryService.h"

#include "Book.h"

#include <algorithm>
#include <cctype>
#include <optional>

LibraryService::LibraryService(IBookRepository& repository,
                               const ILoanPolicy& loanPolicy)
    : repository_(repository), loanPolicy_(loanPolicy), nextId_(1) {
    for (const Book& book : repository_.getAll()) {
        nextId_ = std::max(nextId_, book.id + 1);
    }
}

void LibraryService::addObserver(ILibraryObserver& observer) {
    observers_.push_back(&observer);
}

std::vector<Book> LibraryService::listBooks() const {
    return repository_.getAll();
}

std::vector<Book> LibraryService::searchBooks(const std::string& query) const {
    const std::string normalizedQuery = toLower(query);
    std::vector<Book> matches;
    for (const Book& book : repository_.getAll()) {
        if (toLower(book.title).find(normalizedQuery) != std::string::npos) {
            matches.push_back(book);
        }
    }
    return matches;
}

std::string LibraryService::borrowBook(int id) {
    std::optional<Book> book = repository_.findById(id);
    if (!book) {
        return "No book found with that ID.";
    }
    if (!book->available) {
        return "That book is already borrowed.";
    }
    if (!loanPolicy_.canBorrow(*book)) {
        return "That book is for reference only and cannot be borrowed.";
    }
    book->available = false;
    if (!repository_.update(*book)) {
        return "Could not update the book.";
    }
    notifyObservers({"borrowed", *book});
    return "Book borrowed.";
}

std::string LibraryService::returnBook(int id) {
    std::optional<Book> book = repository_.findById(id);
    if (!book) {
        return "No book found with that ID.";
    }
    if (book->available) {
        return "That book is already in the library.";
    }
    book->available = true;
    if (!repository_.update(*book)) {
        return "Could not update the book.";
    }
    notifyObservers({"returned", *book});
    return "Book returned.";
}

int LibraryService::addBook(const std::string& title, bool referenceOnly) {
    const int id = nextId_++;
    const LoanableBookFactory loanableFactory;
    const ReferenceBookFactory referenceFactory;
    const BookFactory& factory =
        referenceOnly ? static_cast<const BookFactory&>(referenceFactory)
                      : static_cast<const BookFactory&>(loanableFactory);
    repository_.add(factory.create(id, title));
    return id;
}

int LibraryService::addBook(const BookBuilder& builder) {
    const int id = nextId_;
    repository_.add(builder.build(id));
    ++nextId_;
    return id;
}

int LibraryService::addBook(Book book) {
    book.id = nextId_;
    book.available = true;
    repository_.add(book);
    ++nextId_;
    return book.id;
}

void LibraryService::notifyObservers(const LibraryEvent& event) const {
    for (ILibraryObserver* observer : observers_) {
        observer->onLibraryEvent(event);
    }
}

std::string LibraryService::toLower(std::string value) {
    std::transform(value.begin(), value.end(), value.begin(),
                   [](unsigned char character) {
                       return static_cast<char>(std::tolower(character));
                   });
    return value;
}
