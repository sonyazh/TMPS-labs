# Library Management System — Lab 2

## Project goal

Continue the Lab 1 library application and demonstrate Factory Method, Builder,
and Prototype. The Strategy loan policy and Observer activity messages are
retained from Lab 1.

## Creational design patterns

### Builder

Builder constructs an object in steps, keeping the construction process
separate from the completed object. `BookBuilder` configures a title and
reference-only status, then `build(id)` validates the title and creates an
available `Book`. The “Build a book” menu option uses this builder, while
`LibraryService` supplies the next unique ID and stores the result.

### Prototype

Prototype creates a new object by copying an existing one. `BookPrototype`
wraps a `Book` and its `clone()` method returns an independent copy. The “Clone
an existing book” option lets the user choose a source book, clones it, and
asks for a new title. The service assigns the clone a new ID and resets its
availability, while preserving its reference-only setting.

### Factory Method

`BookFactory` declares the virtual `create` factory method. Its concrete
creators, `LoanableBookFactory` and `ReferenceBookFactory`, decide how to
initialize a new `Book`. The sample catalogue and the original “Add a book”
workflow select a creator and call `create` through the `BookFactory`
interface. The calling code requests a book from the creator abstraction,
while the concrete creator supplies the product-specific reference-only
setting.

## Existing Lab 1 patterns

- **Strategy:** `ILoanPolicy` and `StandardLoanPolicy` represent borrowing
  rules.
- **Observer:** `LibraryService` notifies `ConsoleActivityObserver` after a
  successful borrow or return.

## Running

Source code is split into `include/` for declarations and `src/` for
implementations. `src/main.cpp` wires the repository, loan policy, service,
observer, and console UI together.

Compile all source files from this folder with a C++17 compiler:

```text
g++ -std=c++17 -Wall -Wextra -pedantic -Iinclude src\Book.cpp src\InMemoryBookRepository.cpp src\LoanPolicy.cpp src\LibraryService.cpp src\ConsoleActivityObserver.cpp src\ConsoleUI.cpp src\main.cpp -o lab2.exe
```

Run `.\lab2.exe` on Windows (or `./lab2` on other platforms). Menu option 5
uses Factory Method, option 6 uses Builder, and option 7 uses Prototype.
