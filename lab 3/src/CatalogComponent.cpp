#include "CatalogComponent.h"

#include <iostream>
#include <utility>

BookLeaf::BookLeaf(const Book& book) : book_(book) {}

void BookLeaf::display(int indentation) const {
    std::cout << std::string(static_cast<std::size_t>(indentation), ' ')
              << '[' << book_.id << "] " << book_.title << " - "
              << (book_.available ? "Available" : "Borrowed")
              << (book_.referenceOnly ? " (Reference only)" : "") << '\n';
}

CatalogSection::CatalogSection(std::string name) : name_(std::move(name)) {}

void CatalogSection::add(std::unique_ptr<ICatalogComponent> component) {
    children_.push_back(std::move(component));
}

void CatalogSection::display(int indentation) const {
    std::cout << std::string(static_cast<std::size_t>(indentation), ' ')
              << name_ << '\n';
    for (const std::unique_ptr<ICatalogComponent>& child : children_) {
        child->display(indentation + 2);
    }
}
