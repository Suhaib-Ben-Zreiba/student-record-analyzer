#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "record.h"

static void swap_records(Record *a, Record *b) {
    Record temp = *a;
    *a = *b;
    *b = temp;
}

int load_records(const char *filename, Record records[], int max_records, int *invalid_count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return -1;
    }

    char line[256];
    int count = 0;
    *invalid_count = 0;

    while (fgets(line, sizeof(line), file) != NULL && count < max_records) {
        Record r;
        if (sscanf(line, "%d,%49[^,],%d", &r.id, r.name, &r.score) == 3) {
            if (r.score >= 0 && r.score <= 100) {
                records[count++] = r;
            } else {
                (*invalid_count)++;
            }
        } else {
            (*invalid_count)++;
        }
    }

    fclose(file);
    return count;
}

void print_records(const Record records[], int count) {
    int i;
    printf("\nValid Records:\n");
    printf("-----------------------------\n");
    for (i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Score: %d\n",
               records[i].id, records[i].name, records[i].score);
    }
}

void print_summary(const Record records[], int count) {
    if (count == 0) {
        printf("\nNo valid records found.\n");
        return;
    }

    int i;
    int total = 0;
    int highest = records[0].score;
    int lowest = records[0].score;
    int high_index = 0;
    int low_index = 0;

    for (i = 0; i < count; i++) {
        total += records[i].score;

        if (records[i].score > highest) {
            highest = records[i].score;
            high_index = i;
        }

        if (records[i].score < lowest) {
            lowest = records[i].score;
            low_index = i;
        }
    }

    printf("\nSummary:\n");
    printf("-----------------------------\n");
    printf("Records processed: %d\n", count);
    printf("Average score: %.2f\n", (double)total / count);
    printf("Highest score: %d (%s)\n", records[high_index].score, records[high_index].name);
    printf("Lowest score: %d (%s)\n", records[low_index].score, records[low_index].name);
}

int find_record_by_id(const Record records[], int count, int id) {
    int i;
    for (i = 0; i < count; i++) {
        if (records[i].id == id) {
            return i;
        }
    }
    return -1;
}

void sort_records_by_score(Record records[], int count) {
    int i, j;
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - i - 1; j++) {
            if (records[j].score < records[j + 1].score) {
                swap_records(&records[j], &records[j + 1]);
            }
        }
    }
}

int export_cleaned_records(const char *filename, const Record records[], int count) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        return 0;
    }

    int i;
    for (i = 0; i < count; i++) {
        fprintf(file, "%d,%s,%d\n", records[i].id, records[i].name, records[i].score);
    }

    fclose(file);
    return 1;
}
