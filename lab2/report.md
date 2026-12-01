# Library Management System — Lab 2

## Project goal

Extend the Lab 1 library application to demonstrate three structural design
patterns. The program still lists, searches, borrows, returns, and adds books.
Its catalogue is loaded from `catalogue.csv`; changes made while it runs are
kept in memory for that session.

## Structural design patterns

### Adapter

The existing application works with `IBookRepository`, while the legacy CSV
catalogue uses records with fields such as `status`, `access`, and `shelf`.
`CsvBookRepositoryAdapter` translates between those records and the `Book`
model, so `LibraryService` can use the catalogue without depending on its
legacy format.

### Decorator

`LoggingBookRepository` wraps any `IBookRepository` and logs list, find, add,
and update operations before forwarding them. The service uses the same
repository interface, so logging is added without changing its behavior or
library workflow.

### Composite

`ICatalogComponent` gives book leaves and category sections the same
`display` operation. `BookLeaf` represents one book, and `CatalogSection`
contains other components. The “Browse catalogue by category” menu option
displays the tree by treating sections and books uniformly.

## Other structural patterns

- **Bridge** separates an abstraction from its implementation so both can vary
  independently.
- **Facade** provides a simpler interface to a group of subsystem classes.
- **Flyweight** shares common data between many objects to reduce memory use.
- **Proxy** controls access to another object, for example through lazy loading
  or access checks.

## Current implementation

- The CSV adapter maps legacy `in`/`out` and `loanable`/`reference` values to
  the application's book model.
- The logging decorator wraps repository operations without changing the
  library service.
- The category browser builds a composite tree from books and sections.
- Borrowing, returning, searching, and adding books continue to use the Lab 1
  workflows. Added or changed books are held in memory until the program exits.

## Running

Source code is split into `include/` for declarations and `src/` for
implementations. `src/main.cpp` wires the catalogue, adapter, decorator,
service, observer, and console UI together.

From this folder, compile all source files with a C++17 compiler:

```text
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src\Book.cpp src\LegacyCsvCatalogue.cpp src\CsvBookRepositoryAdapter.cpp src\LoggingBookRepository.cpp src\LoanPolicy.cpp src\LibraryService.cpp src\CatalogComponent.cpp src\ConsoleActivityObserver.cpp src\ConsoleUI.cpp src\main.cpp -o lab3.exe
```

Run `.\lab2.exe` from this folder on Windows (or `./lab2` on other platforms)
so the program can find `catalogue.csv`. The CSV header is
`id,title,status,access,shelf`; a status is `in` or `out`, and access is
`loanable` or `reference`. Quoted titles may contain commas.
