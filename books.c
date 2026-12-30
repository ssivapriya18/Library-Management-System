#include <string.h>
#include "lms.h"

#define LINE "+-------+--------------------------------+--------------------------+-----+\n"

static void table_header(void)
{
    printf(LINE);
    printf("| %-5s | %-30s | %-24s | %3s |\n", "ID", "Title", "Author", "Qty");
    printf(LINE);
}

static void table_row(const Book *b)
{
    printf("| %-5d | %-30.30s | %-24.24s | %3d |\n",
           b->id, b->title, b->author, b->quantity);
}

int find_book(int id)
{
    for (int i = 0; i < book_count; i++)
        if (books[i].id == id)
            return i;
    return -1;
}

/* Submenu shared by update and remove; returns index or -1 */
static int select_book(void)
{
    char ch[8], name[LEN];
    int i = -1, matches = 0;

    printf("\nA. By Book ID\nB. By Book Name\nC. Back to Main Menu\n");
    read_text("Choice: ", ch, sizeof ch);

    if (equals_ci(ch, "A")) {
        i = find_book(read_int("Book ID: ", 1));
    } else if (equals_ci(ch, "B")) {
        read_text("Book name: ", name, sizeof name);
        for (int k = 0; k < book_count; k++)
            if (equals_ci(books[k].title, name)) {
                i = k;
                matches++;
            }
        if (matches > 1) {
            printf("Several books have this name. Use the Book ID.\n");
            return -1;
        }
    } else {
        return -1;
    }
    if (i < 0)
        printf("Book not found.\n");
    return i;
}

void add_book(void)
{
    Book b = {0};
    if (book_count == MAX_BOOKS) {
        printf("Library is full.\n");
        return;
    }
    b.id = read_int("Book ID: ", 1);
    if (find_book(b.id) >= 0) {
        printf("This ID already exists.\n");
        return;
    }
    read_text("Title: ", b.title, LEN);
    read_text("Author: ", b.author, LEN);
    b.quantity = read_int("Quantity: ", 0);
    books[book_count++] = b;
    printf("Book added successfully.\n");
}

void update_book(void)
{
    int i = select_book();
    if (i < 0)
        return;
    table_header();
    table_row(&books[i]);
    printf(LINE);
    read_text("New title: ", books[i].title, LEN);
    read_text("New author: ", books[i].author, LEN);
    books[i].quantity = read_int("New available quantity: ", 0);
    printf("Book updated.\n");
}

void remove_book(void)
{
    int i = select_book();
    if (i < 0)
        return;
    for (int k = 0; k < issue_count; k++)
        if (issues[k].book_id == books[i].id && issues[k].return_date == 0) {
            printf("Cannot remove: copies are still issued.\n");
            return;
        }
    memmove(&books[i], &books[i + 1], (book_count - i - 1) * sizeof(Book));
    book_count--;
    printf("Book removed.\n");
}

void search_book(void)
{
    char ch[8], key[LEN] = "";
    int id = 0, found = 0;

    printf("\nA. By Book ID\nB. By Book Name\nC. By Author Name\nD. Back\n");
    read_text("Choice: ", ch, sizeof ch);

    if (equals_ci(ch, "A"))
        id = read_int("Book ID: ", 1);
    else if (equals_ci(ch, "B") || equals_ci(ch, "C"))
        read_text("Search text: ", key, sizeof key);
    else
        return;

    table_header();
    for (int i = 0; i < book_count; i++) {
        int match = equals_ci(ch, "A") ? books[i].id == id
                  : equals_ci(ch, "B") ? contains_ci(books[i].title, key)
                  : contains_ci(books[i].author, key);
        if (match) {
            table_row(&books[i]);
            found++;
        }
    }
    printf(LINE);
    printf("%d book(s) found.\n", found);
}

void view_books(void)
{
    table_header();
    for (int i = 0; i < book_count; i++)
        table_row(&books[i]);
    printf(LINE);
    printf("Total titles: %d\n", book_count);
}
