#ifndef RECORD_H
#define RECORD_H

#define MAX_NAME_LEN 50
#define MAX_RECORDS 200

typedef struct {
    int id;
    char name[MAX_NAME_LEN];
    int score;
} Record;

int load_records(const char *filename, Record records[], int max_records, int *invalid_count);
void print_records(const Record records[], int count);
void print_summary(const Record records[], int count);
int find_record_by_id(const Record records[], int count, int id);
void sort_records_by_score(Record records[], int count);
int export_cleaned_records(const char *filename, const Record records[], int count);

#endif
