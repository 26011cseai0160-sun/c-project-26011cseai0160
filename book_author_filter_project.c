/*
 * Project 28: Multi-Criteria Book & Author Filter
 * C Programming Project
 *
 * Features:
 * - Add and display books
 * - Filter by genre, author, minimum rating, and publication-year range
 * - Sort by rating (high to low) or publication year (newest to oldest)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct {
    char title[50];
    char author[35];
    char genre[20];
    int year;
    float rating;
} BookDetail;

BookDetail books[MAX_BOOKS];
int bookCount = 0;

void readLine(const char *prompt, char *buffer, int size) {
    printf("%s", prompt);
    if (fgets(buffer, size, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    } else {
        buffer[0] = '\0';
    }
}

int readInt(const char *prompt) {
    char line[100], *end;
    long value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) end++;

        if (line[0] != '\0' && *end == '\0' && value >= -2147483647L - 1
            && value <= 2147483647L) {
            return (int)value;
        }
        printf("Invalid input. Please enter a whole number.\n");
    }
}

float readFloat(const char *prompt) {
    char line[100], *end;
    float value;

    while (1) {
        readLine(prompt, line, sizeof(line));
        value = strtof(line, &end);
        while (isspace((unsigned char)*end)) end++;

        if (line[0] != '\0' && *end == '\0') {
            return value;
        }
        printf("Invalid input. Please enter a number.\n");
    }
}

int equalsIgnoreCase(const char *a, const char *b) {
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b))
            return 0;
        a++;
        b++;
    }
    return *a == '\0' && *b == '\0';
}

int containsIgnoreCase(const char *text, const char *pattern) {
    size_t textLen = strlen(text);
    size_t patternLen = strlen(pattern);

    if (patternLen == 0) return 1;
    if (patternLen > textLen) return 0;

    for (size_t i = 0; i <= textLen - patternLen; i++) {
        size_t j = 0;
        while (j < patternLen &&
               tolower((unsigned char)text[i + j]) ==
               tolower((unsigned char)pattern[j])) {
            j++;
        }
        if (j == patternLen) return 1;
    }
    return 0;
}

void printHeader(void) {
    printf("\n%-4s %-25s %-20s %-15s %-8s %-8s\n",
           "No.", "Title", "Author", "Genre", "Year", "Rating");
    printf("-------------------------------------------------------------------------------\n");
}

void printBook(const BookDetail *b, int number) {
    printf("%-4d %-25.25s %-20.20s %-15.15s %-8d %-8.1f\n",
           number, b->title, b->author, b->genre, b->year, b->rating);
}

void displayBooks(void) {
    if (bookCount == 0) {
        printf("\nNo books are stored yet.\n");
        return;
    }

    printHeader();
    for (int i = 0; i < bookCount; i++)
        printBook(&books[i], i + 1);
    printf("\nTotal books: %d\n", bookCount);
}

void addBook(void) {
    BookDetail b;

    if (bookCount >= MAX_BOOKS) {
        printf("\nBook storage is full.\n");
        return;
    }

    printf("\n--- Add a Book ---\n");
    readLine("Enter book title: ", b.title, sizeof(b.title));
    readLine("Enter author name: ", b.author, sizeof(b.author));
    readLine("Enter genre: ", b.genre, sizeof(b.genre));

    if (strlen(b.title) == 0 || strlen(b.author) == 0 ||
        strlen(b.genre) == 0) {
        printf("Title, author and genre cannot be empty. Book not added.\n");
        return;
    }

    b.year = readInt("Enter publication year (1000-2026): ");
    if (b.year < 1000 || b.year > 2026) {
        printf("Invalid publication year. Book not added.\n");
        return;
    }

    b.rating = readFloat("Enter rating (0.0 to 5.0): ");
    if (b.rating < 0.0f || b.rating > 5.0f) {
        printf("Rating must be between 0 and 5. Book not added.\n");
        return;
    }

    books[bookCount++] = b;
    printf("Book added successfully.\n");
}

void filterByGenre(void) {
    char genre[20];
    int found = 0;

    readLine("\nEnter genre to search: ", genre, sizeof(genre));
    printHeader();

    for (int i = 0; i < bookCount; i++) {
        if (equalsIgnoreCase(books[i].genre, genre)) {
            printBook(&books[i], i + 1);
            found++;
        }
    }

    printf("\n%d book(s) found in this genre.\n", found);
    if (!found) printf("No matching books found.\n");
}

void filterByAuthor(void) {
    char author[35];
    int found = 0;

    readLine("\nEnter author name or part of the name: ",
             author, sizeof(author));
    printHeader();

    for (int i = 0; i < bookCount; i++) {
        if (containsIgnoreCase(books[i].author, author)) {
            printBook(&books[i], i + 1);
            found++;
        }
    }

    printf("\n%d book(s) found for this author search.\n", found);
    if (!found) printf("No matching books found.\n");
}

void filterByMinimumRating(void) {
    float minimum;
    int found = 0;

    minimum = readFloat("\nEnter minimum rating (0.0 to 5.0): ");
    if (minimum < 0.0f || minimum > 5.0f) {
        printf("Rating must be between 0 and 5.\n");
        return;
    }

    printHeader();
    for (int i = 0; i < bookCount; i++) {
        if (books[i].rating >= minimum) {
            printBook(&books[i], i + 1);
            found++;
        }
    }

    printf("\n%d book(s) match the rating filter.\n", found);
    if (!found) printf("No matching books found.\n");
}

void filterByYearRange(void) {
    int startYear, endYear, found = 0;

    startYear = readInt("\nEnter starting year: ");
    endYear = readInt("Enter ending year: ");

    if (startYear < 1000 || endYear > 2026 || startYear > endYear) {
        printf("Invalid year range. Use years from 1000 to 2026.\n");
        return;
    }

    printHeader();
    for (int i = 0; i < bookCount; i++) {
        if (books[i].year >= startYear && books[i].year <= endYear) {
            printBook(&books[i], i + 1);
            found++;
        }
    }

    printf("\n%d book(s) found in this year range.\n", found);
    if (!found) printf("No matching books found.\n");
}

void sortByRating(void) {
    BookDetail temp;

    if (bookCount == 0) {
        printf("\nNo books available to sort.\n");
        return;
    }

    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (books[j].rating < books[j + 1].rating) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\nBooks sorted by rating (highest to lowest):\n");
    displayBooks();
}

void sortByYear(void) {
    BookDetail temp;

    if (bookCount == 0) {
        printf("\nNo books available to sort.\n");
        return;
    }

    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (books[j].year < books[j + 1].year) {
                temp = books[j];
                books[j] = books[j + 1];
                books[j + 1] = temp;
            }
        }
    }

    printf("\nBooks sorted by publication year (newest to oldest):\n");
    displayBooks();
}

void showMenu(void) {
    printf("\n========== BOOK & AUTHOR FILTER SYSTEM ==========\n");
    printf("1. Add a book\n");
    printf("2. Display all books\n");
    printf("3. Filter books by genre\n");
    printf("4. Search books by author\n");
    printf("5. Filter books by minimum rating\n");
    printf("6. Filter books by publication-year range\n");
    printf("7. Sort books by rating (high to low)\n");
    printf("8. Sort books by year (newest to oldest)\n");
    printf("0. Exit\n");
    printf("=================================================\n");
}

int main(void) {
    int choice;

    do {
        showMenu();
        choice = readInt("Enter your choice: ");

        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3:
                if (bookCount == 0) printf("\nNo books stored yet.\n");
                else filterByGenre();
                break;
            case 4:
                if (bookCount == 0) printf("\nNo books stored yet.\n");
                else filterByAuthor();
                break;
            case 5:
                if (bookCount == 0) printf("\nNo books stored yet.\n");
                else filterByMinimumRating();
                break;
            case 6:
                if (bookCount == 0) printf("\nNo books stored yet.\n");
                else filterByYearRange();
                break;
            case 7: sortByRating(); break;
            case 8: sortByYear(); break;
            case 0: printf("\nThank you for using the Book & Author Filter System.\n"); break;
            default: printf("\nInvalid choice. Please select from 0 to 8.\n");
        }
    } while (choice != 0);

    return 0;
}
