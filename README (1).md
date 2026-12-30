# Library Management System (C)

A console program to manage books, issue and return them, and calculate late fines.

## Features
- Add, update, remove, search and view books
- Issue and return books with automatic dates (due in 7 days)
- Late fine of Rs.5 per day
- Tables for books and issue records
- Data saved in `books.dat` and `issues.dat`

## Files
| File | Purpose |
|---|---|
| lms.h | Structures, constants, function declarations |
| main.c | Menu |
| books.c | Book functions |
| issue.c | Issue, return, issued list |
| utils.c | Input and file handling |

## Build and run
```
gcc -std=c99 -Wall -o lms main.c books.c issue.c utils.c
./lms
```
On Windows run `lms.exe`.
