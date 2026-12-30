#ifndef LMS_H
#define LMS_H

#include <stdio.h>
#include <time.h>

#define MAX_BOOKS    100
#define MAX_ISSUES   500
#define LEN          50
#define LOAN_DAYS    7
#define FINE_PER_DAY 5
#define BOOK_FILE    "books.dat"
#define ISSUE_FILE   "issues.dat"

typedef struct {
    int id;
    char title[LEN];
    char author[LEN];
    int quantity;              /* available copies */
} Book;

typedef struct {
    int issue_id, book_id, user_id;
    char user_name[LEN];
    char title[LEN];
    time_t issue_date, due_date;
    time_t return_date;        /* 0 = not returned yet */
    int fine;
} Issue;

extern Book books[MAX_BOOKS];
extern Issue issues[MAX_ISSUES];
extern int book_count, issue_count;

/* utils.c */
void read_text(const char *prompt, char *out, int size);
int read_int(const char *prompt, int min);
int contains_ci(const char *text, const char *part);
int equals_ci(const char *a, const char *b);
void load_data(void);
void save_data(void);

/* books.c */
int find_book(int id);
void add_book(void);
void update_book(void);
void remove_book(void);
void search_book(void);
void view_books(void);

/* issue.c */
void issue_book(void);
void return_book(void);
void list_issued(void);

#endif
