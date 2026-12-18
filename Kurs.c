#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME 16
#define MAX_JOBS 10

// Структура заявки на тюнинг
typedef struct {
    char owner_name[MAX_NAME];
    char car_model[32];
    int  parts_count;
    int  price_per_part;
} Job;

// --- Функция 1: переполнение буфера через strcpy ---
void copy_owner(Job *job, const char *input) {
    // Уязвимость CWE-120: если input длиннее 15 символов — переполнение
    strcpy(job->owner_name, input);
}

// --- Функция 2: разыменование NULL ---
Job *find_job(Job *jobs, int count, const char *name) {
    for (int i = 0; i < count; i++) {
        if (strcmp(jobs[i].owner_name, name) == 0) {
            return &jobs[i];
        }
    }
    return NULL; // может вернуть NULL
}

void print_job(Job *job) {
    // Уязвимость CWE-476: job может быть NULL, а мы его разыменовываем
    printf("Владелец: %s, Машина: %s\n", job->owner_name, job->car_model);
}

// --- Функция 3: use-after-free ---
void process_and_free(Job *job) {
    printf("Обрабатываем заявку: %s\n", job->owner_name);
    free(job);
    // Уязвимость CWE-416: обращаемся к памяти после free
    printf("Готово. Имя было: %s\n", job->owner_name);
}

// --- Функция 4: integer overflow при выделении памяти ---
Job *allocate_jobs(int count) {
    // Уязвимость CWE-190: count * sizeof(Job) может переполниться,
    // если count большое, и malloc выделит слишком маленький буфер
    size_t size = count * sizeof(Job);
    Job *arr = malloc(size);
    return arr;
}

// --- Функция 5: деление на ноль ---
double average_price(Job *job) {
    // Уязвимость CWE-369: если parts_count == 0 — деление на ноль
    return (double)job->price_per_part / job->parts_count;
}

// --- Функция 6: выход за границы массива ---
void print_all_jobs(Job *jobs, int count) {
    // Уязвимость CWE-193: i <= count вместо i < count
    for (int i = 0; i <= count; i++) {
        printf("%d: %s\n", i, jobs[i].owner_name);
    }
}

// --- Функция 7: format string vulnerability ---
void log_message(const char *user_input) {
    // Уязвимость CWE-134: если user_input содержит %s, %n — падение/утечка
    printf(user_input);
}

int main(void) {
    // Выделяем память с потенциальным переполнением
    Job *jobs = allocate_jobs(5);
    if (!jobs) return 1;

    // Переполнение буфера при копировании длинного имени
    copy_owner(&jobs[0], "Очень_Длинное_Имя_Владельца_Машины");
    strcpy(jobs[0].car_model, "BMW E30");
    jobs[0].parts_count = 0; // специально для деления на ноль
    jobs[0].price_per_part = 1500;

    // Поиск несуществующей записи → NULL → разыменование
    Job *missing = find_job(jobs, 1, "Несуществующий");
    print_job(missing); // Segfault!

    // Use-after-free
    Job *tmp = malloc(sizeof(Job));
    strcpy(tmp->owner_name, "Тест");
    process_and_free(tmp);

    // Деление на ноль
    double avg = average_price(&jobs[0]);
    printf("Средняя цена: %f\n", avg);

    // Выход за границы массива
    print_all_jobs(jobs, 1);

    // Format string
    log_message("Привет %s %s %n");

    free(jobs);
    return 0;
}