#include <stdio.h>
#include "record.h"

int main(void) {
    Record records[MAX_RECORDS];
    int invalid_count = 0;

    int count = load_records("data.txt", records, MAX_RECORDS, &invalid_count);

    if (count == -1) {
        printf("Error: could not open data file.\n");
        return 1;
    }

    printf("Loaded %d valid records.\n", count);
    printf("Skipped %d invalid records.\n", invalid_count);

    print_records(records, count);
    print_summary(records, count);

    int search_id = 104;
    int index = find_record_by_id(records, count, search_id);

    if (index != -1) {
        printf("\nSearch Result:\n");
        printf("-----------------------------\n");
        printf("Found ID %d -> %s, Score: %d\n",
               records[index].id, records[index].name, records[index].score);
    } else {
        printf("\nRecord with ID %d not found.\n", search_id);
    }

    sort_records_by_score(records, count);

    printf("\nRecords Sorted by Score (High to Low):\n");
    printf("-----------------------------\n");
    print_records(records, count);

    if (export_cleaned_records("cleaned_data.txt", records, count)) {
        printf("\nCleaned records exported to cleaned_data.txt\n");
    } else {
        printf("\nFailed to export cleaned records.\n");
    }

    return 0;
}
