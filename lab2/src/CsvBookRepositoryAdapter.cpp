#include "CsvBookRepositoryAdapter.h"

CsvBookRepositoryAdapter::CsvBookRepositoryAdapter(LegacyCsvCatalogue& catalogue)
    : catalogue_(catalogue) {}

std::vector<Book> CsvBookRepositoryAdapter::getAll() const {
    std::vector<Book> books;
    for (const LegacyCsvRecord& record : catalogue_.readRecords()) {
        books.push_back(toBook(record));
    }
    return books;
}

std::optional<Book> CsvBookRepositoryAdapter::findById(int id) const {
    const std::optional<LegacyCsvRecord> record = catalogue_.findRecord(id);
    if (!record) {
        return std::nullopt;
    }
    return toBook(*record);
}

void CsvBookRepositoryAdapter::add(const Book& book) {
    catalogue_.insertRecord(toLegacyRecord(book));
}

bool CsvBookRepositoryAdapter::update(const Book& book) {
    return catalogue_.replaceRecord(toLegacyRecord(book));
}

Book CsvBookRepositoryAdapter::toBook(const LegacyCsvRecord& record) {
    return {record.id, record.title, record.status == "in",
            record.access == "reference", record.shelf};
}

LegacyCsvRecord CsvBookRepositoryAdapter::toLegacyRecord(const Book& book) {
    return {book.id, book.title, book.available ? "in" : "out",
            book.referenceOnly ? "reference" : "loanable", book.category};
}
