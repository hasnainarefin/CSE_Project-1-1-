#ifndef TICKET_H
#define TICKET_H

#include "train.h"

typedef struct {
    char bookedBy[50];
    int trainNo;
    char passenger[50];
    char mobile[20];
    int seat;
} Ticket;

int duplicateBooking(int trainNo, const char *pass, const char *mobile);
void bookTicket(Train *trains, size_t *train_count, const char user[]);
void cancelTicket(Train *trains, size_t train_count, const char user[]);
void viewTickets(const char user[], int isAdmin);

#endif
