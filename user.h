#ifndef USER_H
#define USER_H

typedef struct {
    char username[50];
    char password[50];
} User;


void clean(char *s);
void registerUser(void);
int loginUser(char out_user[]);

#endif
