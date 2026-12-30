#include "lms.h"

void loadData(void)
{
    char line[512];
    FILE *f = fopen(BOOKS_FILE, "r");
    if (f) {
        while (bookCount < MAX_BOOKS && fgets(line, sizeof line, f)) {
            Book b;
            if (sscanf(line, "%d|%99[^|]|%99[^|]|%d",
                       &b.id, b.title, b.author, &b.quantity) == 4)
                books[bookCount++] = b;
        }
        fclose(f);
    }

    f = fopen(ISSUES_FILE, "r");
    if (f) {
        while (issueCount < MAX_ISSUES && fgets(line, sizeof line, f)) {
            Issue s;
            long long issued, due, returned;
            if (sscanf(line, "%d|%d|%d|%99[^|]|%lld|%lld|%lld|%d",
                       &s.issueId, &s.bookId, &s.userId, s.userName,
                       &issued, &due, &returned, &s.fine) == 8) {
                s.issueDate = (time_t)issued;
                s.dueDate = (time_t)due;
                s.returnDate = (time_t)returned;
                issues[issueCount++] = s;
            }
        }
        fclose(f);
    }
}

void saveData(void)
{
    FILE *b = fopen(BOOKS_FILE, "w");
    FILE *s = fopen(ISSUES_FILE, "w");
    if (!b || !s) {
        puts("Error: could not save data.");
        if (b) fclose(b);
        if (s) fclose(s);
        return;
    }
    for (int i = 0; i < bookCount; i++)
        fprintf(b, "%d|%s|%s|%d\n", books[i].id, books[i].title,
                books[i].author, books[i].quantity);
    for (int k = 0; k < issueCount; k++)
        fprintf(s, "%d|%d|%d|%s|%lld|%lld|%lld|%d\n",
                issues[k].issueId, issues[k].bookId, issues[k].userId,
                issues[k].userName, (long long)issues[k].issueDate,
                (long long)issues[k].dueDate, (long long)issues[k].returnDate,
                issues[k].fine);
    fclose(b);
    fclose(s);
    puts("Data saved.");
}
