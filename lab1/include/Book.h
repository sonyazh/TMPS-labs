#pragma once

#include <memory>
#include <string>

struct Book {
    int id;
    std::string title;
    bool available;
    bool referenceOnly;
};

class BookFactory {
public:
    virtual ~BookFactory() = default;
    virtual Book create(int id, const std::string& title) const = 0;
};

class LoanableBookFactory : public BookFactory {
public:
    Book create(int id, const std::string& title) const override;
};

class ReferenceBookFactory : public BookFactory {
public:
    Book create(int id, const std::string& title) const override;
};

class BookBuilder {
public:
    BookBuilder& setTitle(std::string title);
    BookBuilder& setReferenceOnly(bool referenceOnly);
    Book build(int id) const;

private:
    std::string title_;
    bool referenceOnly_ = false;
};

class BookPrototype {
public:
    explicit BookPrototype(Book book);
    std::unique_ptr<BookPrototype> clone() const;
    Book& book();

private:
    Book book_;
};
