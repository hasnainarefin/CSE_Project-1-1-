#include "ticket.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int duplicateBooking(int trainNo, const char *pass, const char *mobile)
{
    FILE *f = fopen("tickets.txt", "rb");
    if (!f)
        return 0;
    Ticket t;
    while (fread(&t, sizeof t, 1, f) == 1)
    {
        if (t.trainNo == trainNo && strcmp(t.passenger, pass) == 0 && strcmp(t.mobile, mobile) == 0)
        {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}

void bookTicket(Train *trains, size_t *train_count, const char user[])
{
    if (!trains || *train_count == 0)
    {
        puts("No trains available.");
        return;
    }
    int tno;
    printf("Enter train number to book: ");
    if (scanf("%d", &tno) != 1)
    {
        while (getchar() != '\n')
            ;
        puts("Invalid.");
        return;
    }
    getchar();

    long long idx = -1;
    for (size_t i = 0; i < *train_count; ++i)
        if (trains[i].number == tno)
        {
            idx = i;
            break;
        }
    if (idx == -1)
    {
        puts("Train not found.");
        return;
    }
    if (trains[idx].seats <= 0)
    {
        puts("No seats available.");
        return;
    }

    int qty;
    printf("How many tickets (1-4)? ");
    if (scanf("%d", &qty) != 1)
    {
        while (getchar() != '\n')
            ;
        return;
    }
    getchar();
    if (qty < 1 || qty > 4)
    {
        puts("Allowed 1 to 4.");
        return;
    }
    if (qty > trains[idx].seats)
    {
        printf("Only %d seats available.\n", trains[idx].seats);
        return;
    }

    char mobile[20], passenger[50];
    printf("Contact mobile (digits): ");
    if (!fgets(mobile, sizeof mobile, stdin))
        return;
    mobile[strcspn(mobile, "\n")] = '\0';

    FILE *f = fopen("tickets.txt", "ab");
    if (!f)
    {
        puts("Cannot open tickets file.");
        return;
    }

    for (int k = 0; k < qty; ++k)
    {
        printf("Passenger %d name: ", k + 1);
        if (!fgets(passenger, sizeof passenger, stdin))
            break;
        passenger[strcspn(passenger, "\n")] = '\0';

        if (duplicateBooking(tno, passenger, mobile))
        {
            printf("Duplicate: %s with mobile %s on train %d. Skipping.\n", passenger, mobile, tno);
            continue;
        }

        Ticket tk;
        strncpy(tk.bookedBy, user, sizeof tk.bookedBy - 1);
        tk.bookedBy[sizeof tk.bookedBy - 1] = '\0';
        tk.trainNo = tno;
        strncpy(tk.passenger, passenger, sizeof tk.passenger - 1);
        tk.passenger[sizeof tk.passenger - 1] = '\0';
        strncpy(tk.mobile, mobile, sizeof tk.mobile - 1);
        tk.mobile[sizeof tk.mobile - 1] = '\0';
        tk.seat = trains[idx].seats;
        trains[idx].seats--;
        fwrite(&tk, sizeof tk, 1, f);
        printf("Booked: %s | Train %d | Seat %d\n", tk.passenger, tk.trainNo, tk.seat);
    }
    fclose(f);
    if (!saveTrains(trains, *train_count))
        puts("Warning: could not save trains to file.");
}

void cancelTicket(Train *trains, size_t train_count, const char user[])
{
    char name[50], mobile[20];
    printf("Passenger name to cancel: ");
    if (!fgets(name, sizeof name, stdin))
        return;
    name[strcspn(name, "\n")] = '\0';
    printf("Contact mobile: ");
    if (!fgets(mobile, sizeof mobile, stdin))
        return;
    mobile[strcspn(mobile, "\n")] = '\0';

    FILE *in = fopen("tickets.txt", "rb");
    if (!in)
    {
        puts("No tickets booked.");
        return;
    }
    FILE *out = fopen("temp_tickets.txt", "wb");
    if (!out)
    {
        fclose(in);
        puts("Error.");
        return;
    }

    Ticket t;
    int found = 0;
    while (fread(&t, sizeof t, 1, in) == 1)
    {
        if (strcmp(t.passenger, name) == 0 && strcmp(t.mobile, mobile) == 0)
        {
           
            for (size_t i = 0; i < train_count; ++i)
            {
                if (trains[i].number == t.trainNo)
                {
                    trains[i].seats++;
                    break;
                }
            }
            found = 1;
            printf("Cancelled ticket: %s, train %d, seat %d (requested by %s)\n",
                   t.passenger, t.trainNo, t.seat, user);
        }
        else
        {
            fwrite(&t, sizeof t, 1, out);
        }
    }

    fclose(in);
    fclose(out);
    remove("tickets.txt");
    rename("temp_tickets.txt", "tickets.txt");

    if (found)
    {
        if (!saveTrains(trains, train_count))
            puts("Warning: could not save updated trains.");
    }
    else
    {
        puts("Ticket not found.");
    }
}

void viewTickets(const char user[], int isAdmin)
{
    FILE *f = fopen("tickets.txt", "rb");
    if (!f)
    {
        puts("No tickets.");
        return;
    }
    Ticket t;
    printf("\n%-15s %-8s %-8s %-12s\n", "Passenger", "Train", "Seat", "BookedBy");
    printf("\n");
    int any = 0;
    while (fread(&t, sizeof t, 1, f) == 1)
    {
        if (isAdmin || strcmp(t.bookedBy, user) == 0)
        {
            printf("%-15s %-8d %-8d %-12s\n", t.passenger, t.trainNo, t.seat, t.bookedBy);
            any = 1;
        }
    }
    if (!any)
        printf(isAdmin ? "No tickets found.\n" : "You have no tickets.\n");
    fclose(f);
}
