#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include "lms.h"

void read_text(const char *prompt, char *out, int size)
{
    char buf[256];
    do {
        printf("%s", prompt);
        fflush(stdout);
        if (!fgets(buf, sizeof buf, stdin)) {   /* input closed */
            save_data();
            exit(0);
        }
        if (!strchr(buf, '\n')) {               /* discard extra input */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) { }
        }
        buf[strcspn(buf, "\r\n")] = '\0';
    } while (buf[0] == '\0');
    snprintf(out, size, "%s", buf);
}

int read_int(const char *prompt, int min)
{
    char buf[32], *end;
    long value;
    for (;;) {
        read_text(prompt, buf, sizeof buf);
        value = strtol(buf, &end, 10);
        if (*end == '\0' && value >= min && value <= 1000000)
            return (int)value;
        printf("Invalid input. Enter a number from %d to 1000000.\n", min);
    }
}

/* case-insensitive partial match */
int contains_ci(const char *text, const char *part)
{
    for (; *text; text++) {
        size_t i = 0;
        while (part[i] && tolower((unsigned char)text[i]) ==
                          tolower((unsigned char)part[i]))
            i++;
        if (!part[i])
            return 1;
    }
    return 0;
}

int equals_ci(const char *a, const char *b)
{
    return strlen(a) == strlen(b) && contains_ci(a, b);
}

static int load_file(const char *name, void *data, size_t size, int max)
{
    FILE *fp = fopen(name, "rb");
    int n = 0;
    if (fp) {
        n = (int)fread(data, size, max, fp);
        fclose(fp);
    }
    return n;
}

static void save_file(const char *name, const void *data, size_t size, int n)
{
    FILE *fp = fopen(name, "wb");
    if (!fp) {
        printf("Error: cannot write %s\n", name);
        return;
    }
    if (fwrite(data, size, n, fp) != (size_t)n)
        printf("Error: %s was not saved completely\n", name);
    fclose(fp);
}

void load_data(void)
{
    book_count = load_file(BOOK_FILE, books, sizeof(Book), MAX_BOOKS);
    issue_count = load_file(ISSUE_FILE, issues, sizeof(Issue), MAX_ISSUES);
}

void save_data(void)
{
    save_file(BOOK_FILE, books, sizeof(Book), book_count);
    save_file(ISSUE_FILE, issues, sizeof(Issue), issue_count);
}
