#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define CLR() system("cls")
#else
#define CLR() printf("\033[H\033[J")
#endif

#include "train.h"
#include "user.h"
#include "ticket.h"

int adminMenu(Train *trains, size_t *count);

int main(void)
{
    size_t tcount = 0;
    Train *trains = loadTrains(&tcount);

    int choice;
    char currentUser[50] = {0};
    int logged = 0, role = 0; 

    while (1)
    {
        CLR();
        puts("=== Railway Ticketing ===");
        if (!logged)
        {
            printf("1.Register \n2.Login \n3.Exit\n");
            printf("Choice: ");
            if (scanf("%d", &choice) != 1)
            {
                while (getchar() != '\n')
                    ;
                continue;
            }
            getchar();
            if (choice == 1)
            {
                registerUser();
            }
            else if (choice == 2)
            {
                char user[50] = {0};
                int r = loginUser(user);
                if (r)
                {
                    logged = 1;
                    role = r;
                    strncpy(currentUser, user, sizeof currentUser - 1);
                    currentUser[49] = '\0';
                    printf("Welcome %s\n", currentUser);
                }
                else
                    printf("Login failed.\n");
            }
            else
                break;
            printf("Press Enter...");
            getchar();
        }
        else
        {
            CLR();
            printf("Hello: %s\n", currentUser);
            if (role == 2)
            {
                int res = adminMenu(trains, &tcount);
                if (res == 2)
                {
                    logged = 0;
                    role = 0;
                    currentUser[0] = '\0';
                    puts("Admin logged out.");
                    puts("Press Enter...");
                    getchar();
                }
                else
                {
                    puts("Returned to main menu.");
                    puts("Press Enter...");
                    getchar();
                }
            }
            else
            {
                puts("1.View trains\t2.Search trains\t3.Book ticket\t4.Cancel ticket\t5.My tickets\t6.Logout\t");
                printf("Choice: ");
                if (scanf("%d", &choice) != 1)
                {
                    while (getchar() != '\n')
                        ;
                    continue;
                }
                getchar();
                switch (choice)
                {
                case 1:
                    showTrains(trains, tcount);
                    break;
                case 2:
                    searchTrains(trains, tcount);
                    break;
                case 3:
                    showTrains(trains, tcount);
                    bookTicket(trains, &tcount, currentUser);
                    break;
                case 4:
                    cancelTicket(trains, tcount, currentUser);
                    break;
                case 5:
                    viewTickets(currentUser, 0);
                    break;
                case 6:
                    logged = 0;
                    role = 0;
                    currentUser[0] = '\0';
                    puts("Logged out.");
                    break;
                default:
                    break;
                }
                puts("\nPress Enter...");
                getchar();
            }
        }
    }

    free(trains);
    return 0;
}

int adminMenu(Train *trains, size_t *count)
{
    int ch;
    do
    {
        puts("\n!!!!!!  Admin Menu  !!!!!!");
        puts("1.View trains   2.View users  3.View all tickets  4.Logout admin  5.Back");
        printf("Choice: ");
        if (scanf("%d", &ch) != 1)
        {
            while (getchar() != '\n')
                ;
            ch = 0;
        }
        getchar();

        if (ch == 1)
        {
            showTrains(trains, *count);
        }
        
        else if (ch == 2)
        {
            FILE *fu = fopen("users.txt", "rb");
            if (!fu)
            {
                puts("No users.");
                continue;
            }
            User u;
            puts("\nRegistered users:");
            while (fread(&u, sizeof u, 1, fu) == 1)
                printf("%s\n", u.username);
            fclose(fu);
        }
        else if (ch == 3)
        {
            viewTickets(NULL, 1);
        }
        else if (ch == 4)
        {
            return 2;
        }
        else if (ch == 5)
        {
            return 1;
        }
    } while (1);
    return 0;
}
