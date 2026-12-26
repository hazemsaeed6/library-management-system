# Library Management System

A console-based Library Management System written in C++, built with structs and file I/O.

3rd Place - Faculty Student Projects Competition (2025), among ~70 projects, Obour University for Science and Technology (OUST).

## Features

- **Two roles:** Admin and Student, each with its own menu.
- **Admin:** add books (with input validation), delete books, and list all books with their availability status.
- **Student:** create an account, log in, browse books, borrow a book, and return it.
- **Persistent storage:** books are saved to `books.txt` and accounts to `users.txt`, so data survives between runs.
- **Starter catalog:** loads three default books on first run.
- **Safe input:** non-numeric menu input is rejected instead of crashing.

## Build and run

`g++ -o library main.cpp`

`./library`

Admin login for testing: `admin` / `admin`

## Author

Hazem Saeed Osman Elattar - Computer Science & Artificial Intelligence student at OUST.
