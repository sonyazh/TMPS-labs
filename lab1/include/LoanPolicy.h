#pragma once

#include "Book.h"

class ILoanPolicy {
public:
    virtual ~ILoanPolicy() = default;
    virtual bool canBorrow(const Book& book) const = 0;
};

class StandardLoanPolicy : public ILoanPolicy {
public:
    bool canBorrow(const Book& book) const override;
};
