#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include "database.h"

void print_menu(void) {
    printf("\nПЕРСОНАЛЬНАЯ БАЗА ДАННЫХ\n");
    printf("1. Загрузить данные из файла\n");
    printf("2. Вывести все записи\n");
    printf("3. Изменить запись\n");
    printf("4. Найти запись\n");
    printf("5. Отсортировать записи\n");
    printf("6. Сохранить данные в новый файл\n");
    printf("0. Выход\n");
    printf("Ваш выбор: ");
}

int main(void) {
    train_t trains[MAX_RECORDS];
    int size = 0;
    int choice = -1;
    int res;
    int ch;
    char fname[100];

#ifdef _WIN32
    system("chcp 65001 > nul");
    setlocale(LC_ALL, ".UTF-8");
    setlocale(LC_NUMERIC, "C");
#else
    setlocale(LC_ALL, "");
    setlocale(LC_NUMERIC, "C");
#endif

    while (choice != 0) {
        print_menu();
        res = scanf("%d", &choice);
        if (res == EOF) {
            break;
        }
        if (res != 1) {
            printf("Ошибка ввода! Введите номер пункта меню.\n");
            while ((ch = getchar()) != '\n' && ch != EOF) {
            }
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: {
                int loaded;
                printf("Введите имя файла (например, data/example.txt): ");
                if (scanf("%99s", fname) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    break;
                }
                loaded = input_file(fname, trains);
                if (loaded >= 0) {
                    size = loaded;
                    printf("Загружено записей: %d\n", size);
                }
                break;
            }
            case 2:
                if (size == 0) {
                    printf("Данные не загружены. Сначала выберите пункт 1.\n");
                } else {
                    print_records(trains, size);
                }
                break;
            case 3: {
                int num;
                if (size == 0) {
                    printf("Данные не загружены. Сначала выберите пункт 1.\n");
                    break;
                }
                print_records(trains, size);
                printf("Введите номер записи (1..%d): ", size);
                if (scanf("%d", &num) != 1 || num < 1 || num > size) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("Ошибка: такой записи не существует.\n");
                } else {
                    edit_record(trains, size, num - 1);
                }
                break;
            }
            case 4: {
                int field;
                train_t *found;
                if (size == 0) {
                    printf("Данные не загружены. Сначала выберите пункт 1.\n");
                    break;
                }
                printf("Поиск по полю:\n");
                printf("1. Номер поезда\n");
                printf("2. Направление\n");
                printf("Ваш выбор: ");
                if (scanf("%d", &field) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("Ошибка ввода.\n");
                    break;
                }
                found = search_record(trains, size, field);
                if (found != NULL) {
                    printf("\nНайдена запись:\n");
                    print_record(found);
                } else {
                    printf("Запись не найдена.\n");
                }
                break;
            }
            case 5: {
                int field;
                if (size == 0) {
                    printf("Данные не загружены. Сначала выберите пункт 1.\n");
                    break;
                }
                printf("Сортировать по полю:\n");
                printf("1. Номер поезда\n");
                printf("2. Направление\n");
                printf("3. Расстояние\n");
                printf("4. Средняя скорость\n");
                printf("Ваш выбор: ");
                if (scanf("%d", &field) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    printf("Ошибка ввода.\n");
                    break;
                }
                sort_records(trains, size, field);
                break;
            }
            case 6:
                if (size == 0) {
                    printf("Данные не загружены. Сначала выберите пункт 1.\n");
                    break;
                }
                printf("Введите имя нового файла: ");
                if (scanf("%99s", fname) != 1) {
                    while ((ch = getchar()) != '\n' && ch != EOF) {
                    }
                    break;
                }
                if (output_file(fname, trains, size) == 1) {
                    printf("Данные сохранены в файл \"%s\".\n", fname);
                }
                break;
            case 0:
                printf("Работа программы завершена.\n");
                break;
            default:
                printf("Неизвестная команда. Выберите пункт от 0 до 6.\n");
                break;
        }
    }

    return 0;
}
