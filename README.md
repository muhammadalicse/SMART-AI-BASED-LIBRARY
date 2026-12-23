# Smart Library Management System

**Course:** CSE-122 -- Computer Programming Lab\
**University:** Sukkur IBA University\
**Department:** Computer Systems Engineering\
**Student:** Muhammad Ali\
**CMS ID:** 133-25-0036

## Project Overview

The Smart Library Management System is a menu-driven console application
developed in C++. It helps manage a small book catalogue and basic
borrowing records. The program demonstrates fundamental programming
concepts including structures, arrays, user-defined functions, loops,
conditional statements, input validation, and text-file handling.

> **Implementation note:** This README describes the submitted C++
> version. The current source code does not include an AI API or
> AI-based recommendation feature.

## Features

-   Search books by title.
-   Search books by author.
-   Display all books and their availability.
-   Sort books by supported fields.
-   Issue an available book to a member.
-   Return a book using its active issue record.
-   View currently issued books.
-   Display library summary information.
-   Save and reload library activity using a text file.
-   Handle invalid menu selections and basic input errors.

## Technologies and Concepts

-   **Language:** C++
-   **Standard headers used:** `iostream`, `string`, `fstream`, and
    `cctype`
-   **Data structures:** `Book` and `IssueRecord` structures
-   **Storage:** Fixed-size arrays
-   **Persistence:** Text-file input/output
-   **Interface:** Console-based menu

## Project Files

-   `main.cpp` --- C++ source code (use the actual source filename in
    your repository).
-   `library_data.txt` --- data file created/used by the program to
    preserve availability and issue records.
-   `README.md` --- project documentation.

The program may create `library_data.txt` when data is saved. Keep this
file in the program's working directory when running the application.

## Requirements

-   A C++ compiler such as **g++** or a compatible IDE (for example,
    Code::Blocks or Visual Studio).
-   A terminal/command prompt to run the compiled program, unless using
    an IDE.

## How to Compile and Run

If your source file is named `main.cpp`, compile it with:

``` bash
g++ -std=c++11 main.cpp -o smart_library
```

Run on Windows:

``` bash
smart_library.exe
```

Run on Linux/macOS:

``` bash
./smart_library
```

If your source file has a different name, replace `main.cpp` in the
compile command with that filename.

## How to Use

1.  Compile and start the program.
2.  Select an operation from the displayed menu.
3.  Enter the requested search term, book ID, sorting choice, or member
    name.
4.  Follow the messages shown in the console.
5.  Select the save option to store the current data, or use the
    save-and-exit option to save and close the program.

### Menu Operations

    Option Operation
  -------- -----------------------
         1 Search book by title
         2 Search book by author
         3 Show all books
         4 Sort books
         5 Issue a book
         6 Return a book
         7 Show issued books
         8 Library summary
         9 Save data
         0 Save and Exit

## Data Storage

The application uses the text file `library_data.txt` to store selected
library state, including available-copy counts, issue counts, and issue
records. On startup, the program attempts to load previously saved data.
If the file does not yet exist, the predefined catalogue is used.

## Testing Evidence

The submitted console screenshots document the following observed
outputs:

-   Book details displayed for a selected book.
-   A title search using the entered spelling `harry porter`, which
    returned no match.
-   The catalogue displayed through the Show All Books option.
-   The main menu displayed.
-   Invalid menu choice `99` handled with an invalid-choice message.

Issue and return operations should only be marked as successfully tested
after their actual console runs have been captured. Do not treat an
expected result as an observed result.

## Limitations

-   The catalogue is predefined and has a fixed capacity.
-   The program is console-based.
-   It uses a local text file rather than a database.
-   It does not currently implement AI recommendations, user
    authentication, due dates, overdue tracking, or fine calculation.

## Possible Future Improvements

-   Add a graphical user interface.
-   Use a database for larger catalogues.
-   Add librarian/member authentication.
-   Add due dates, overdue tracking, and fine calculation.
-   Consider AI-based book recommendations in a future version, if
    approved and implemented.

## Author

**Muhammad Ali**\
CMS ID: **133-25-0036**\
CSE-122 Computer Programming Lab\
Sukkur IBA University
