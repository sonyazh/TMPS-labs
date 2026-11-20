#include "Book.h"

Book BookFactory::create(int id, const std::string& title, bool referenceOnly,
                         const std::string& category) {
    return {id, title, true, referenceOnly, category};
}
