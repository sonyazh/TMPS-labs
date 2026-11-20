#include "ConsoleActivityObserver.h"
#include "ConsoleUI.h"
#include "CsvBookRepositoryAdapter.h"
#include "LegacyCsvCatalogue.h"
#include "LibraryService.h"
#include "LoggingBookRepository.h"
#include "LoanPolicy.h"

#include <exception>
#include <iostream>

int main() {
    try {
        LegacyCsvCatalogue legacyCatalogue("catalogue.csv");
        CsvBookRepositoryAdapter adaptedRepository(legacyCatalogue);
        LoggingBookRepository repository(adaptedRepository);
        StandardLoanPolicy loanPolicy;
        LibraryService library(repository, loanPolicy);
        ConsoleActivityObserver activityObserver;
        library.addObserver(activityObserver);
        ConsoleUI console(library);
        console.run();
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Could not start the library: " << error.what() << '\n';
        return 1;
    }
}
