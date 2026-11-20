#pragma once

#include "IBookRepository.h"
#include "LegacyCsvCatalogue.h"

class CsvBookRepositoryAdapter : public IBookRepository {
public:
    explicit CsvBookRepositoryAdapter(LegacyCsvCatalogue& catalogue);

    std::vector<Book> getAll() const override;
    std::optional<Book> findById(int id) const override;
    void add(const Book& book) override;
    bool update(const Book& book) override;

private:
    static Book toBook(const LegacyCsvRecord& record);
    static LegacyCsvRecord toLegacyRecord(const Book& book);

    LegacyCsvCatalogue& catalogue_;
};
