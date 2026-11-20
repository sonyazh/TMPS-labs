#include "LoanPolicy.h"

bool StandardLoanPolicy::canBorrow(const Book& book) const {
    return !book.referenceOnly;
}
