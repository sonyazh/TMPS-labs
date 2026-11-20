#include "ConsoleActivityObserver.h"
#include "ConsoleUI.h"
#include "InMemoryBookRepository.h"
#include "LibraryService.h"
#include "LoanPolicy.h"

int main() {
    InMemoryBookRepository repository;
    StandardLoanPolicy loanPolicy;
    LibraryService library(repository, loanPolicy);
    ConsoleActivityObserver activityObserver;
    library.addObserver(activityObserver);
    ConsoleUI console(library);
    console.run();
    return 0;
}
