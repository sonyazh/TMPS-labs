#pragma once

#include "Book.h"

#include <optional>
#include <vector>

class IBookRepository {
public:
    virtual ~IBookRepository() = default;
    virtual std::vector<Book> getAll() const = 0;
    virtual std::optional<Book> findById(int id) const = 0;
    virtual void add(const Book& book) = 0;
    virtual bool update(const Book& book) = 0;
};
