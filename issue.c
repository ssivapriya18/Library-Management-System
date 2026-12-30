#include "lms.h"

static void format_date(time_t t, char *out)
{
    if (t == 0)
        snprintf(out, 11, "-");
    else
        strftime(out, 11, "%d-%m-%Y", localtime(&t));
}

/* today at 12:00 plus some days (noon avoids daylight-saving errors) */
static time_t date_after(int days)
{
    time_t now = time(NULL);
    struct tm d = *localtime(&now);
    d.tm_hour = 12;
    d.tm_min = d.tm_sec = 0;
    d.tm_mday += days;
    d.tm_isdst = -1;
    return mktime(&d);
}

void issue_book(void)
{
    Issue r = {0};
    int i;

    if (issue_count == MAX_ISSUES) {
        printf("Issue register is full.\n");
        return;
    }
    r.book_id = read_int("Book ID: ", 1);
    i = find_book(r.book_id);
    if (i < 0) {
        printf("Book not found.\n");
        return;
    }
    if (books[i].quantity == 0) {
        printf("No copies available.\n");
        return;
    }
    r.user_id = read_int("User ID: ", 1);
    for (int k = 0; k < issue_count; k++)
        if (issues[k].book_id == r.book_id && issues[k].user_id == r.user_id &&
            issues[k].return_date == 0) {
            printf("This user already has this book.\n");
            return;
        }
    read_text("User name: ", r.user_name, LEN);

    r.issue_id = issue_count + 1;
    snprintf(r.title, LEN, "%s", books[i].title);
    r.issue_date = date_after(0);
    r.due_date = date_after(LOAN_DAYS);
    issues[issue_count++] = r;
    books[i].quantity--;
    save_data();

    char due[11];
    format_date(r.due_date, due);
    printf("Book issued. Due date: %s\n", due);
}

void return_book(void)
{
    int book_id = read_int("Book ID: ", 1);
    int user_id = read_int("User ID: ", 1);

    for (int k = 0; k < issue_count; k++) {
        Issue *r = &issues[k];
        if (r->book_id != book_id || r->user_id != user_id || r->return_date)
            continue;

        r->return_date = date_after(0);
        double diff = difftime(r->return_date, r->due_date) / 86400.0;
        int late = diff > 0 ? (int)(diff + 0.5) : 0;
        r->fine = late * FINE_PER_DAY;

        int i = find_book(book_id);
        if (i >= 0)
            books[i].quantity++;
        save_data();
        printf("Book returned. Late days: %d, Fine: Rs.%d\n", late, r->fine);
        return;
    }
    printf("No active issue record found.\n");
}

#define LINE "+-----+------+--------------------+------+--------------+------------+------------+------------+------+\n"

void list_issued(void)
{
    char d1[11], d2[11], d3[11];

    printf(LINE);
    printf("| %-3s | %-4s | %-18s | %-4s | %-12s | %-10s | %-10s | %-10s | %-4s |\n",
           "No", "Book", "Title", "User", "Name", "Issued", "Due",
           "Returned", "Fine");
    printf(LINE);
    for (int k = 0; k < issue_count; k++) {
        const Issue *r = &issues[k];
        format_date(r->issue_date, d1);
        format_date(r->due_date, d2);
        format_date(r->return_date, d3);
        printf("| %-3d | %-4d | %-18.18s | %-4d | %-12.12s | %-10s | %-10s | %-10s | %4d |\n",
               r->issue_id, r->book_id, r->title, r->user_id, r->user_name,
               d1, d2, d3, r->fine);
    }
    printf(LINE);
    printf("Total records: %d\n", issue_count);
}
