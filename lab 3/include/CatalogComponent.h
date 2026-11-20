#pragma once

#include "Book.h"

#include <memory>
#include <string>
#include <vector>

class ICatalogComponent {
public:
    virtual ~ICatalogComponent() = default;
    virtual void display(int indentation) const = 0;
};

class BookLeaf : public ICatalogComponent {
public:
    explicit BookLeaf(const Book& book);
    void display(int indentation) const override;

private:
    Book book_;
};

class CatalogSection : public ICatalogComponent {
public:
    explicit CatalogSection(std::string name);
    void add(std::unique_ptr<ICatalogComponent> component);
    void display(int indentation) const override;

private:
    std::string name_;
    std::vector<std::unique_ptr<ICatalogComponent>> children_;
};
