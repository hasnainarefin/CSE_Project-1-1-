#include "user.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void clean(char *s) {
    if (!s) return;
    s[strcspn(s, "\n")] = '\0';
}

void registerUser(void) {
    User u;
    printf("Enter new username: ");
    if (!fgets(u.username, sizeof u.username, stdin)) return;
    clean(u.username);
    if (strcmp(u.username, "admin") == 0) {
        puts("Cannot register 'admin'.");
        return;
    }
    printf("Enter new password: ");
    if (!fgets(u.password, sizeof u.password, stdin)) return;
    clean(u.password);

    FILE *f = fopen("users.txt", "ab");
    if (!f) { puts("Error opening users file."); return; }
    fwrite(&u, sizeof u, 1, f);
    fclose(f);
    puts("Registered successfully.");
}

int loginUser(char out_user[]) {
    char uname[50], pass[50];
    printf("Username: ");
    if (!fgets(uname, sizeof uname, stdin)) return 0;
    clean(uname);
    printf("Password: ");
    if (!fgets(pass, sizeof pass, stdin)) return 0;
    clean(pass);

    if (strcmp(uname, "admin") == 0 && strcmp(pass, "admin123") == 0) {
        strcpy(out_user, "admin");
        return 2;
    }

    FILE *f = fopen("users.txt", "rb");
    if (!f) { puts("No users registered yet."); return 0; }
    User u;
    while (fread(&u, sizeof u, 1, f) == 1) {
        if (strcmp(u.username, uname) == 0 && strcmp(u.password, pass) == 0) {
            strncpy(out_user, uname, 49);
            out_user[49] = '\0';
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}
