#ifndef DATABASE_H
#define DATABASE_H

#define MAX_RECORDS 100
#define DIR_LEN 64
#define PATH_LEN 160
#define MINS_IN_HOUR 60
#define HOURS_IN_DAY 24

typedef struct {
    int num;
    int h_otb;
    int m_otb;
    int h_prib;
    int m_prib;
    char direction[DIR_LEN];
    double distance;
} train_t;

double trip_hours(const train_t *t);
double avg_speed(const train_t *t);
void print_record(const train_t *record);
void print_records(const train_t *records, int size);
void edit_record(train_t *records, int size, int index);
train_t *search_record(train_t *records, int size, int field);
int cmp_num(const void *a, const void *b);
int cmp_dir(const void *a, const void *b);
int cmp_dist(const void *a, const void *b);
int cmp_speed(const void *a, const void *b);
void sort_records(train_t *records, int size, int field);
int input_file(const char *filename, train_t *records);
int output_file(const char *filename, const train_t *records, int size);

#endif
