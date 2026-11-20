#pragma once

#include "IBookRepository.h"

#include <string>

class LoggingBookRepository : public IBookRepository {
public:
    explicit LoggingBookRepository(IBookRepository& repository);

    std::vector<Book> getAll() const override;
    std::optional<Book> findById(int id) const override;
    void add(const Book& book) override;
    bool update(const Book& book) override;

private:
    static void log(const std::string& operation);

    IBookRepository& repository_;
};
