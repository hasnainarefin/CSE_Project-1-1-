#include "train.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifndef _WIN32
#include <strings.h> 
#endif

#define INITIAL_CAP 16

Train *loadTrains(size_t *count) {
    *count = 0;
    FILE *f = fopen("trains.txt", "r");
    if (!f) return NULL;

    size_t cap = INITIAL_CAP;
    Train *arr = malloc(cap * sizeof *arr);
    if (!arr) { fclose(f); return NULL; }

    while (1) {
        Train t;
        int r = fscanf(f, "%d %49s %49s %49s %d",
                       &t.number, t.name, t.start, t.dest, &t.seats);
        if (r != 5) break;
        if (*count >= cap) {
            cap *= 2;
            Train *tmp = realloc(arr, cap * sizeof *tmp);
            if (!tmp) { free(arr); fclose(f); *count = 0; return NULL; }
            arr = tmp;
        }
        arr[(*count)++] = t;
    }

    fclose(f);
    if (*count == 0) { free(arr); return NULL; }
    return arr;
}

int saveTrains(const Train *trains, size_t count) {
    FILE *f = fopen("trains.txt", "w");
    if (!f) return 0;
    for (size_t i = 0; i < count; ++i) {
        fprintf(f, "%d %s %s %s %d\n",
                trains[i].number,
                trains[i].name,
                trains[i].start,
                trains[i].dest,
                trains[i].seats);
    }
    fclose(f);
    return 1;
}

void showTrains(const Train *trains, size_t count) {
    if (!trains || count == 0) {
        puts("No trains available.");
        return;
    }
    printf("\n%-8s %-30s %-20s %-12s %-7s\n", "TrainNo", "Name", "Start", "Dest", "Seats");
    printf("\n");
    for (size_t i = 0; i < count; ++i) {
        printf("%-8d %-30s %-20s %-12s %-7d\n",
               trains[i].number, trains[i].name, trains[i].start, trains[i].dest, trains[i].seats);
    }
}

void searchTrains(const Train *trains, size_t count) {
    if (!trains || count == 0) { puts("No trains available."); return; }
    char s[50], d[50];
    printf("Starting station: ");
    if (!fgets(s, sizeof s, stdin)) return;
    s[strcspn(s, "\n")] = '\0';
    printf("Destination station: ");
    if (!fgets(d, sizeof d, stdin)) return;
    d[strcspn(d, "\n")] = '\0';

    int found = 0;
    puts("\nMatches:");
    for (size_t i = 0; i < count; ++i) {
    #ifdef _WIN32
        if (_stricmp(trains[i].start, s) == 0 && _stricmp(trains[i].dest, d) == 0)
    #else
        if (strcasecmp(trains[i].start, s) == 0 && strcasecmp(trains[i].dest, d) == 0)
    #endif
        {
            printf("%d %s %s->%s Seats:%d\n",
                   trains[i].number, trains[i].name, trains[i].start, trains[i].dest, trains[i].seats);
            found = 1;
        }
    }
    if (!found) printf("No trains from %s to %s.\n", s, d);
}
