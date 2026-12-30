#include <stdlib.h>
#include <string.h>
#ifndef _WIN32
#include <termios.h>
#include <unistd.h>
#endif
#include "lms.h"

#define ADMIN_FILE "admin.txt"
#define MAX_TRIES  3

/* Simple hash (djb2) so the password isn't stored as plain text.
   Good enough for a student project, not for real security. */
static unsigned long hashText(const char *s)
{
    unsigned long h = 5381;
    while (*s) h = (h * 33 + (unsigned char)*s++) & 0xFFFFFFFFUL;
    return h;
}

/* Reads a password without showing it (Linux/macOS). */
static void readPassword(const char *prompt, char *out, int size)
{
#ifndef _WIN32
    struct termios old, hidden;
    int isTerminal = tcgetattr(STDIN_FILENO, &old) == 0;
    if (isTerminal) {
        hidden = old;
        hidden.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &hidden);
    }
    readText(prompt, out, size);
    if (isTerminal) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &old);
        putchar('\n');
    }
#else
    readText(prompt, out, size);
#endif
}

static void createAdmin(void)
{
    char user[TEXT_LEN], pass[TEXT_LEN], again[TEXT_LEN];
    puts("First run: create the admin account.");
    readText("New username: ", user, sizeof user);
    for (;;) {
        readPassword("New password: ", pass, sizeof pass);
        readPassword("Confirm password: ", again, sizeof again);
        if (strcmp(pass, again) == 0) break;
        puts("Passwords do not match.");
    }
    FILE *f = fopen(ADMIN_FILE, "w");
    if (!f) { puts("Error: could not save the account."); exit(1); }
    fprintf(f, "%s|%lu\n", user, hashText(pass));
    fclose(f);
    puts("Account created. Please log in.");
}

int login(void)
{
    FILE *f = fopen(ADMIN_FILE, "r");
    if (!f) {
        createAdmin();
        f = fopen(ADMIN_FILE, "r");
        if (!f) return 0;
    }
    char savedUser[TEXT_LEN];
    unsigned long savedHash;
    int ok = fscanf(f, "%99[^|]|%lu", savedUser, &savedHash) == 2;
    fclose(f);
    if (!ok) { puts("admin.txt is damaged. Delete it and restart."); return 0; }

    for (int attempt = 1; attempt <= MAX_TRIES; attempt++) {
        char user[TEXT_LEN], pass[TEXT_LEN];
        readText("Username: ", user, sizeof user);
        readPassword("Password: ", pass, sizeof pass);
        if (strcmp(user, savedUser) == 0 && hashText(pass) == savedHash) {
            puts("Login successful.");
            return 1;
        }
        printf("Wrong username or password (%d left).\n", MAX_TRIES - attempt);
    }
    return 0;
}
