#include "lms.h"

void issueBook(void)
{
    if (issueCount == MAX_ISSUES) { puts("Issue register is full."); return; }

    int i = findBook(readInt("Book ID: ", 1, 999999));
    if (i < 0) { puts("Book not found."); return; }
    if (books[i].quantity == 0) { puts("No copies available."); return; }

    Issue s = {0};
    s.issueId = issueCount ? issues[issueCount - 1].issueId + 1 : 1;
    s.bookId = books[i].id;
    s.userId = readInt("User ID: ", 1, 999999);
    readText("User name: ", s.userName, sizeof s.userName);
    s.issueDate = today();
    s.dueDate = addDays(s.issueDate, LOAN_DAYS);

    issues[issueCount++] = s;
    books[i].quantity--;
    saveData();

    char due[16];
    formatDate(s.dueDate, due, sizeof due);
    printf("Issued. Due date: %s\n", due);
}

void returnBook(void)
{
    int bookId = readInt("Book ID: ", 1, 999999);
    int userId = readInt("User ID: ", 1, 999999);

    for (int k = 0; k < issueCount; k++) {
        Issue *s = &issues[k];
        if (s->bookId != bookId || s->userId != userId || s->returnDate != 0)
            continue;
        s->returnDate = today();
        s->fine = calculateFine(s->dueDate, s->returnDate);
        int i = findBook(bookId);
        if (i >= 0) books[i].quantity++;
        saveData();
        printf("Book returned. Fine: Rs. %d\n", s->fine);
        return;
    }
    puts("No open issue record found.");
}

void listIssued(void)
{
    if (issueCount == 0) puts("No issue records.");
    for (int k = 0; k < issueCount; k++) {
        const Issue *s = &issues[k];
        char issued[16], due[16], returned[16];
        formatDate(s->issueDate, issued, sizeof issued);
        formatDate(s->dueDate, due, sizeof due);
        formatDate(s->returnDate, returned, sizeof returned);
        int i = findBook(s->bookId);

        printf("\nIssue #%d | Book %d: %s\n", s->issueId, s->bookId,
               i >= 0 ? books[i].title : "(removed)");
        printf("User %d: %s\n", s->userId, s->userName);
        printf("Issued: %s  Due: %s  Returned: %s  Fine: Rs. %d\n",
               issued, due, returned, s->fine);
    }
}
