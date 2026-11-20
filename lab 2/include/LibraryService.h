#pragma once

#include "IBookRepository.h"
#include "LibraryObserver.h"
#include "LoanPolicy.h"

#include <string>
#include <vector>

class LibraryService {
public:
    LibraryService(IBookRepository& repository, const ILoanPolicy& loanPolicy);

    void addObserver(ILibraryObserver& observer);
    std::vector<Book> listBooks() const;
    std::vector<Book> searchBooks(const std::string& query) const;
    std::string borrowBook(int id);
    std::string returnBook(int id);
    int addBook(const std::string& title, bool referenceOnly);
    int addBook(const BookBuilder& builder);
    int addBook(Book book);

private:
    void notifyObservers(const LibraryEvent& event) const;
    static std::string toLower(std::string value);

    IBookRepository& repository_;
    const ILoanPolicy& loanPolicy_;
    int nextId_;
    std::vector<ILibraryObserver*> observers_;
};
