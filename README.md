# Multi-Criteria Book & Author Filter

**C Programming Project — Project No. 28**

## What the project does

This menu-driven C program stores book details and lets the user search, filter, and sort the collection. Each book contains a title, author, genre, publication year, and rating.

### Features

- Add a book (up to 100 books during one run)
- Display all stored books
- Filter by exact genre (case-insensitive)
- Search by full or partial author name (case-insensitive)
- Filter by minimum rating
- Filter by publication-year range
- Sort by rating from highest to lowest
- Sort by publication year from newest to oldest

## Concepts used

Structures, arrays of structures, functions, loops, conditional statements, string handling, searching, and bubble sort.

## Requirements

A C compiler such as GCC or MinGW.

## How to compile

```bash
gcc -std=c11 -Wall -Wextra -Wpedantic book_author_filter_project.c -o book_filter
```

## How to run

On Linux or macOS:

```bash
./book_filter
```

On Windows (MinGW):

```bash
book_filter.exe
```

## Sample input

```text
1
The Alchemist
Paulo Coelho
Fiction
1988
4.5
1
Wings of Fire
A P J Abdul Kalam
Biography
1999
4.8
3
Fiction
4
kalam
5
4.5
6
1980
2000
7
8
0
```

## Sample output (illustrative excerpts)

```text
Book added successfully.
Book added successfully.

No.  Title                     Author               Genre           Year     Rating
1    The Alchemist             Paulo Coelho          Fiction         1988     4.5

1 book(s) found in this genre.

1 book(s) found for this author search.

Books sorted by rating (highest to lowest):

Books sorted by publication year (newest to oldest):
```

## Notes and limitations

- Book records are held in memory and are available only until the program exits. The current assignment description does not require file storage.
- The program supports up to 100 books in one execution.
- Publication years are validated from 1000 through 2026, and ratings from 0.0 through 5.0.
