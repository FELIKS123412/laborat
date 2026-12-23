#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "database.h"

static void clear_stdin_line(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int is_valid_time(int hours, int minutes) {
    return hours >= 0 && hours < HOURS_IN_DAY && minutes >= 0 && minutes < MINS_IN_HOUR;
}

double trip_hours(const train_t *t) {
    int otb_mins;
    int prib_mins;

    if (t == NULL) {
        return 0.0;
    }

    otb_mins = t->h_otb * MINS_IN_HOUR + t->m_otb;
    prib_mins = t->h_prib * MINS_IN_HOUR + t->m_prib;
    if (prib_mins <= otb_mins) {
        prib_mins += HOURS_IN_DAY * MINS_IN_HOUR;
    }

    return (double)(prib_mins - otb_mins) / (double)MINS_IN_HOUR;
}

double avg_speed(const train_t *t) {
    double hours;

    if (t == NULL || t->distance <= 0.0) {
        return 0.0;
    }

    hours = trip_hours(t);
    if (hours <= 0.0) {
        return 0.0;
    }

    return t->distance / hours;
}

void print_record(const train_t *record) {
    if (record == NULL) {
        printf("[пустая запись]\n");
        return;
    }

    printf("Поезд %-5d | %-20s | Отб: %02d:%02d | Приб: %02d:%02d | %7.2f км | %6.2f км/ч\n",
           record->num,
           record->direction,
           record->h_otb,
           record->m_otb,
           record->h_prib,
           record->m_prib,
           record->distance,
           avg_speed(record));
}

void print_records(const train_t *records, int size) {
    int i;

    if (records == NULL || size <= 0) {
        printf("Список записей пуст.\n");
        return;
    }

    printf("\nСписок поездов (всего %d):\n", size);
    printf("----------------------------------------------------------------------------------------\n");
    for (i = 0; i < size; i++) {
        printf("%2d) ", i + 1);
        print_record(&records[i]);
    }
    printf("----------------------------------------------------------------------------------------\n");
}

void edit_record(train_t *records, int size, int index) {
    int field;
    int new_num;
    int h;
    int m;
    double new_dist;

    if (records == NULL || index < 0 || index >= size) {
        printf("Ошибка: неверный номер записи.\n");
        return;
    }

    printf("\nТекущая запись:\n");
    print_record(&records[index]);

    printf("\nЧто изменить?\n");
    printf("1. Номер поезда\n");
    printf("2. Время отбытия\n");
    printf("3. Время прибытия\n");
    printf("4. Направление\n");
    printf("5. Расстояние\n");
    printf("Ваш выбор: ");

    if (scanf("%d", &field) != 1) {
        clear_stdin_line();
        printf("Ошибка ввода.\n");
        return;
    }

    switch (field) {
        case 1:
            printf("Новый номер поезда: ");
            if (scanf("%d", &new_num) != 1 || new_num <= 0) {
                clear_stdin_line();
                printf("Ошибка: номер поезда должен быть положительным числом.\n");
                return;
            }
            records[index].num = new_num;
            break;
        case 2:
            printf("Новое время отбытия (часы минуты): ");
            if (scanf("%d %d", &h, &m) != 2 || !is_valid_time(h, m)) {
                clear_stdin_line();
                printf("Ошибка: введите корректное время (часы 0..23, минуты 0..59).\n");
                return;
            }
            records[index].h_otb = h;
            records[index].m_otb = m;
            break;
        case 3:
            printf("Новое время прибытия (часы минуты): ");
            if (scanf("%d %d", &h, &m) != 2 || !is_valid_time(h, m)) {
                clear_stdin_line();
                printf("Ошибка: введите корректное время (часы 0..23, минуты 0..59).\n");
                return;
            }
            records[index].h_prib = h;
            records[index].m_prib = m;
            break;
        case 4:
            printf("Новое направление (без пробелов): ");
            if (scanf("%63s", records[index].direction) != 1) {
                clear_stdin_line();
                printf("Ошибка ввода направления.\n");
                return;
            }
            break;
        case 5:
            printf("Новое расстояние (км): ");
            if (scanf("%lf", &new_dist) != 1 || new_dist <= 0.0) {
                clear_stdin_line();
                printf("Ошибка: расстояние должно быть положительным.\n");
                return;
            }
            records[index].distance = new_dist;
            break;
        default:
            printf("Неверный пункт меню.\n");
            return;
    }

    printf("\nОбновлённая запись:\n");
    print_record(&records[index]);
}

train_t *search_record(train_t *records, int size, int field) {
    int i;
    int num;
    char dir[DIR_LEN];

    if (records == NULL || size <= 0) {
        return NULL;
    }

    if (field == 1) {
        printf("Введите номер поезда: ");
        if (scanf("%d", &num) != 1) {
            clear_stdin_line();
            printf("Ошибка ввода номера.\n");
            return NULL;
        }
        for (i = 0; i < size; i++) {
            if (records[i].num == num) {
                return &records[i];
            }
        }
    } else if (field == 2) {
        printf("Введите направление (без пробелов): ");
        if (scanf("%63s", dir) != 1) {
            clear_stdin_line();
            printf("Ошибка ввода направления.\n");
            return NULL;
        }
        for (i = 0; i < size; i++) {
            if (strcmp(records[i].direction, dir) == 0) {
                return &records[i];
            }
        }
    } else {
        printf("Ошибка: неверное поле поиска.\n");
    }

    return NULL;
}

int cmp_num(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;

    if (t1->num < t2->num) {
        return -1;
    }
    if (t1->num > t2->num) {
        return 1;
    }
    return 0;
}

int cmp_dir(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;

    return strcmp(t1->direction, t2->direction);
}

int cmp_dist(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;

    if (t1->distance < t2->distance) {
        return -1;
    }
    if (t1->distance > t2->distance) {
        return 1;
    }
    return 0;
}

int cmp_speed(const void *a, const void *b) {
    const train_t *t1 = (const train_t *)a;
    const train_t *t2 = (const train_t *)b;
    double s1 = avg_speed(t1);
    double s2 = avg_speed(t2);

    if (s1 < s2) {
        return -1;
    }
    if (s1 > s2) {
        return 1;
    }
    return 0;
}

void sort_records(train_t *records, int size, int field) {
    if (records == NULL || size <= 0) {
        printf("Нет данных для сортировки.\n");
        return;
    }

    switch (field) {
        case 1:
            qsort(records, (size_t)size, sizeof(train_t), cmp_num);
            break;
        case 2:
            qsort(records, (size_t)size, sizeof(train_t), cmp_dir);
            break;
        case 3:
            qsort(records, (size_t)size, sizeof(train_t), cmp_dist);
            break;
        case 4:
            qsort(records, (size_t)size, sizeof(train_t), cmp_speed);
            break;
        default:
            printf("Ошибка: неверное поле сортировки.\n");
            return;
    }

    printf("Сортировка выполнена.\n");
    print_records(records, size);
}

int input_file(const char *filename, train_t *records) {
    FILE *f;
    int count;
    int res;
    train_t item;

    if (filename == NULL || records == NULL) {
        return -1;
    }

    f = fopen(filename, "rt");
    if (f == NULL && strchr(filename, '/') == NULL && strchr(filename, '\\') == NULL) {
        char path[PATH_LEN];
        snprintf(path, sizeof(path), "data/%s", filename);
        f = fopen(path, "rt");
    }
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл \"%s\".\n", filename);
        return -1;
    }

    count = 0;
    while (count < MAX_RECORDS) {
        res = fscanf(f, "%d %d %d %d %d %63s %lf",
                     &item.num,
                     &item.h_otb, &item.m_otb,
                     &item.h_prib, &item.m_prib,
                     item.direction,
                     &item.distance);
        if (res == EOF) {
            break;
        }
        if (res != 7 || item.num <= 0 || !is_valid_time(item.h_otb, item.m_otb) ||
            !is_valid_time(item.h_prib, item.m_prib) || item.distance <= 0.0) {
            printf("Ошибка формата данных в файле (запись %d).\n", count + 1);
            fclose(f);
            return -1;
        }
        records[count] = item;
        count++;
    }

    fclose(f);
    if (count == 0) {
        printf("Предупреждение: файл \"%s\" не содержит записей.\n", filename);
    }
    return count;
}

int output_file(const char *filename, const train_t *records, int size) {
    FILE *f;
    int i;

    if (filename == NULL || records == NULL || size <= 0) {
        printf("Ошибка: некорректные параметры сохранения.\n");
        return -1;
    }

    f = fopen(filename, "wt");
    if (f == NULL) {
        printf("Ошибка: не удалось создать файл \"%s\".\n", filename);
        return -1;
    }

    for (i = 0; i < size; i++) {
        fprintf(f, "%d %02d %02d %02d %02d %s %.2f\n",
                records[i].num,
                records[i].h_otb, records[i].m_otb,
                records[i].h_prib, records[i].m_prib,
                records[i].direction,
                records[i].distance);
    }

    if (ferror(f)) {
        fclose(f);
        printf("Ошибка записи в файл \"%s\".\n", filename);
        return -1;
    }

    if (fclose(f) != 0) {
        printf("Ошибка закрытия файла \"%s\".\n", filename);
        return -1;
    }

    return 1;
}
