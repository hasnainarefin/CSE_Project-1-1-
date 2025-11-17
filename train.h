#ifndef TRAIN_H
#define TRAIN_H

#include <stddef.h>

typedef struct {
    int number;
    char name[50];
    char start[50];
    char dest[50];
    int seats;
} Train;

Train *loadTrains(size_t *count);

int saveTrains(const Train *trains, size_t count);

void showTrains(const Train *trains, size_t count);
void searchTrains(const Train *trains, size_t count);

#endif
