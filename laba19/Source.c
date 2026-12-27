// Лабораторная работа 19, вариант 22. Сайкин М.С., БТИИ-261
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef _WIN32
#include <windows.h>
#endif

// Читает строку (в консоли Windows правильно принимает русские буквы)
void read_line(const char* prompt, char* buf, int size) {
    printf("%s", prompt);
    fflush(stdout);
    int done = 0;
#ifdef _WIN32
    HANDLE h = GetStdHandle(STD_INPUT_HANDLE);
    DWORD mode, n = 0;
    if (GetConsoleMode(h, &mode)) {
        wchar_t w[128];
        if (!ReadConsoleW(h, w, 127, &n, NULL)) exit(1);
        w[n] = 0;
        if (!WideCharToMultiByte(CP_UTF8, 0, w, -1, buf, size, NULL, NULL)) buf[0] = 0;
        done = 1;
    }
#endif
    if (!done && !fgets(buf, size, stdin)) exit(1);
    buf[strcspn(buf, "\r\n")] = 0;
}

int read_int(const char* prompt, int lo, int hi) {
    char line[400];
    int x;
    for (;;) {
        read_line(prompt, line, sizeof(line));
        if (sscanf(line, "%d", &x) == 1 && x >= lo && x <= hi) return x;
        printf("Введите число от %d до %d\n", lo, hi);
    }
}

double read_double(const char* prompt) {
    char line[400];
    double x;
    for (;;) {
        read_line(prompt, line, sizeof(line));
        if (sscanf(line, "%lf", &x) == 1 && isfinite(x)) return x;
        puts("Введите число (дробная часть через точку).");
    }
}

/* ---------- Задание 1: number.txt ---------- */
void task1(void) {
    const char* fname = "number.txt";
    FILE* out = fopen(fname, "at");   // "at" - дозапись в конец
    if (out == NULL) {
        puts("Ошибка открытия файла для записи");
        return;
    }
    fseek(out, 0, SEEK_END);
    if (ftell(out) == 0)
        fprintf(out, "%d\n", 5);      // новый файл: произвольная цифра
    else
        fprintf(out, "%.2f\n", 12.56); // далее добавляем число с новой строки
    fclose(out);
    puts("Число записано в number.txt");
}

/* ---------- Задание 2: temp.txt ---------- */
// Табулируемая функция
double func(double x) {
    return sin(x);
}

void task2(void) {
    int mode = read_int("1 - записать в новый файл, 2 - дописать: ", 1, 2);
    double a = read_double("Начало интервала: ");
    double b = read_double("Конец интервала: ");
    double h = read_double("Шаг: ");
    if (h <= 0 || b < a || (b - a) / h > 10000) {
        puts("Неверный интервал или шаг");
        return;
    }
    FILE* out = fopen("temp.txt", mode == 1 ? "wt" : "at");
    if (out == NULL) {
        puts("Ошибка открытия файла для записи");
        return;
    }
    fprintf(out, "Интервал [%g; %g], шаг %g\n", a, b, h);
    int count = (int)floor((b - a) / h + 1e-9) + 1;
    for (int i = 0; i < count; i++) {
        double x = a + i * h;
        fprintf(out, "%10.4f %10.4f\n", x, func(x));
    }
    fclose(out);
    printf("В temp.txt записано значений: %d\n", count);
}

/* ---------- Задание 3: рейсы ---------- */
typedef struct {
    char number[32];
    int departure;          // минуты от полуночи
    int arrival;
    char direction[128];
    char model[128];
    float distance;         // км
} Flight;

void input_text(const char* prompt, char* dest, int size) {
    char line[400];
    do read_line(prompt, line, sizeof(line));
    while (line[0] == 0 || (int)strlen(line) >= size);
    strcpy(dest, line);
}

int input_time(const char* prompt) {
    char line[400];
    int h, m;
    for (;;) {
        read_line(prompt, line, sizeof(line));
        if (sscanf(line, "%d:%d", &h, &m) == 2 && h >= 0 && h < 24 && m >= 0 && m < 60)
            return h * 60 + m;
        puts("Формат времени ЧЧ:ММ");
    }
}

Flight input_flight(void) {
    Flight f;
    char line[400];
    input_text("Номер рейса: ", f.number, sizeof(f.number));
    f.departure = input_time("Время вылета (ЧЧ:ММ): ");
    f.arrival = input_time("Время прилёта (ЧЧ:ММ): ");
    input_text("Направление: ", f.direction, sizeof(f.direction));
    input_text("Марка самолёта: ", f.model, sizeof(f.model));
    do read_line("Расстояние, км: ", line, sizeof(line));
    while (sscanf(line, "%f", &f.distance) != 1 || f.distance <= 0);
    return f;
}

// Длительность полёта, с учётом перехода через полночь
int duration(Flight f) {
    return (f.arrival - f.departure + 1440) % 1440;
}

void put_flight(Flight f) {
    printf("\nРейс: %s\nВылет: %02d:%02d\nПрилёт: %02d:%02d\n", f.number,
        f.departure / 60, f.departure % 60, f.arrival / 60, f.arrival % 60);
    printf("Направление: %s\nСамолёт: %s\nРасстояние: %.0f км\n",
        f.direction, f.model, f.distance);
    printf("Длительность: %d ч %d мин\n", duration(f) / 60, duration(f) % 60);
}

// Пробелы заменяются на _, чтобы строку можно было прочитать через %s
void no_spaces(char* s) {
    for (; *s; s++)
        if (*s == ' ' || *s == '\t') *s = '_';
}

int writefile(const char* fname, const Flight* f, int size) {
    FILE* out = fopen(fname, "wt");
    if (out == NULL) {
        puts("Ошибка открытия файла для записи");
        return 0;
    }
    for (int i = 0; i < size; i++)
        fprintf(out, "Рейс: %s ; Вылет: %02d:%02d ; Прилёт: %02d:%02d ; "
            "Направление: %s ; Самолёт: %s ; Расстояние: %.0f\n",
            f[i].number, f[i].departure / 60, f[i].departure % 60,
            f[i].arrival / 60, f[i].arrival % 60,
            f[i].direction, f[i].model, f[i].distance);
    return fclose(out) == 0;
}

void task3(void) {
    Flight f[10];
    int n = read_int("Количество рейсов (5..10): ", 5, 10);
    for (int i = 0; i < n; i++) {
        printf("\nРейс %d из %d\n", i + 1, n);
        f[i] = input_flight();
        no_spaces(f[i].number);
        no_spaces(f[i].direction);
        no_spaces(f[i].model);
    }
    if (writefile("flights.txt", f, n))
        puts("\nДанные записаны в flights.txt");

    int longest = 0;
    for (int i = 1; i < n; i++)
        if (duration(f[i]) > duration(f[longest])) longest = i;
    puts("\nРейс с максимальной длительностью:");
    put_flight(f[longest]);
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    puts("--- Задание 1 ---");
    task1();
    puts("\n--- Задание 2 ---");
    task2();
    puts("\n--- Задание 3 ---");
    task3();
    return 0;
}