#pragma once

#include "IBookRepository.h"

class InMemoryBookRepository : public IBookRepository {
public:
    InMemoryBookRepository();

    std::vector<Book> getAll() const override;
    std::optional<Book> findById(int id) const override;
    void add(const Book& book) override;
    bool update(const Book& updatedBook) override;

private:
    std::vector<Book> books_;
};
