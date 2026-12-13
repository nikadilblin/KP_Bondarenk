/*
    Автор: Бондаренко Вероника Арсеновна, группа бИД-261, вариант 4.
    Программа анализа функций Y(x) и V(x): расчёты, таблицы, график,
    файлы, поиск и перенос первого минимума целочисленного массива.
*/
#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <locale.h>

#define ARRAY_MAX_SIZE 100          /* Максимальный размер массива. */
#define SCREEN_HEIGHT 20            /* Строк в текстовом графике. */
#define SCREEN_WIDTH 60             /* Столбцов в текстовом графике. */
#define MAX_MENU_ITEMS 8            /* Пункт выхода из главного меню. */
#define FIXED_VALUE_COUNT 10        /* Число точек во втором режиме. */
#define MAX_ARGUMENT 1e150          /* Ограничение входных чисел. */
#define POINT_PRECISION 0.000000001 /* Точность попадания в границу. */

double calc_y(double x);
double calc_v(double x);
double calc_value(double x, int func_type);
int is_number_allowed(double value);
int is_valid(double x, int func_type);
int clear_buffer();
int read_int(int* p_value);
int read_double(double* p_value);
int read_function_type();
double get_point(double xn, double xk, double h, int i);
int read_interval(double* p_start, double* p_end, double* p_step);
int print_calculation(double x, int func_type);
int process_single_value(int func_type);
int process_tabulation(int func_type);
int process_graph();
int process_subtask_2();
int process_array();
int process_file_read(int func_type);
int process_file_write(int func_type);
int process_find_max(int func_type);
int process_linear_search(int func_type);
int process_subtask_3();

/* Главное меню программы. */
int main() {
    int choice;
    system("chcp 1251 > nul");
    setlocale(LC_ALL, "Russian");
    printf("=========================================\n"
        "  Программа для вычисления функций Y(x) и V(x)\n"
        "  Вариант 4. Студент: Бондаренко В.А.\n"
        "=========================================\n");
    while (1) {
        printf("\n=== ГЛАВНОЕ МЕНЮ ===\n"
            "Y(x) = x * arctg(x) - ln(sqrt(1 + x^2))\n"
            "V(x) = 1 + sqrt(cos(x^2 + 1)), x > 1\n"
            "       -2 - sin^2(x), 0 <= x <= 1\n"
            "       exp(-cos(x)), x < 0\n"
            "1. Вычислить Y(x)\n2. Вычислить V(x)\n"
            "3. Табуляция Y(x)\n4. Табуляция V(x)\n"
            "5. Построить график\n6. Подзадача 2 (режимы расчёта)\n"
            "7. Подзадача 3 (дополнительные операции)\n"
            "8. Выход\nВыбор: ");
        if (!read_int(&choice)) {
            printf("Ошибка ввода! Введите число.\n");
            continue;
        }
        if (choice == MAX_MENU_ITEMS) {
            printf("Завершение программы.\n");
            break;
        }
        switch (choice) {
        case 1:
            process_single_value(1);
            break;
        case 2:
            process_single_value(2);
            break;
        case 3:
            process_tabulation(1);
            break;
        case 4:
            process_tabulation(2);
            break;
        case 5:
            process_graph();
            break;
        case 6:
            process_subtask_2();
            break;
        case 7:
            if (process_subtask_3()) {
                return 0;
            }
            break;
        default:
            printf("Неверный пункт меню.\n");
            break;
        }
    }
    return 0;
}

/* Вычисление Y(x). */
double calc_y(double x) {
    return x * atan(x) - log(sqrt(1.0 + x * x));
}

/* Вычисление V(x) по трём ветвям. */
double calc_v(double x) {
    if (x > 1.0) {
        return 1.0 + sqrt(cos(x * x + 1.0));
    }
    if (x >= 0.0 && x <= 1.0) {
        return -2.0 - sin(x) * sin(x);
    }
    if (x < 0.0) {
        return exp(-cos(x));
    }
    return 0.0;
}

/* Вызов выбранной функции через указатель. */
double calc_value(double x, int func_type) {
    double (*function_pointer)(double);
    function_pointer = (func_type == 1) ? calc_y : calc_v;
    return function_pointer(x);
}

/* Проверка допустимого диапазона числа. */
int is_number_allowed(double value) {
    return value >= -MAX_ARGUMENT && value <= MAX_ARGUMENT;
}

/* Проверка области допустимых значений. */
int is_valid(double x, int func_type) {
    if (!is_number_allowed(x)) {
        return 0;
    }
    if (func_type == 2 && x > 1.0) {
        return cos(x * x + 1.0) >= 0.0;
    }
    return func_type == 1 || (func_type == 2 && x <= 1.0);
}

/* Пропуск остатка строки, включая EOF. */
int clear_buffer() {
    int c;
    int count = 0;
    while ((c = getchar()) != '\n' && c != EOF) {
        count++;
    }
    return count;
}

/* Чтение целого числа. */
int read_int(int* p_value) {
    int read_result = scanf("%d", p_value);
    if (read_result != 1) {
        clear_buffer();
        return 0;
    }
    return 1;
}

/* Чтение вещественного числа. */
int read_double(double* p_value) {
    int read_result = scanf("%lf", p_value);
    if (read_result != 1 || !is_number_allowed(*p_value)) {
        clear_buffer();
        return 0;
    }
    return 1;
}

/* Выбор Y(x) или V(x). */
int read_function_type() {
    int func_type;
    printf("1 - Y(x), 2 - V(x): ");
    if (!read_int(&func_type) || (func_type != 1 && func_type != 2)) {
        printf("Ошибка: выберите функцию 1 или 2.\n");
        return 0;
    }
    return func_type;
}

/* Получение очередной точки таблицы. */
double get_point(double xn, double xk, double h, int i) {
    double x = xn + i * h;
    if (fabs(x - xk) <= h * POINT_PRECISION) {
        return xk;
    }
    return x;
}

/* Вывод результата для одного аргумента. */
int print_calculation(double x, int func_type) {
    if (!is_valid(x, func_type)) {
        printf("x = %.10g, Ошибка ОДЗ.\n", x);
        return 0;
    }
    printf("x = %.10g, f(x) = %.10g\n", x, calc_value(x, func_type));
    return 1;
}

/* Вычисление функции для одного x. */
int process_single_value(int func_type) {
    double x;
    printf("Введите x: ");
    if (!read_double(&x)) {
        printf("Ошибка ввода x.\n");
        return 0;
    }
    if (is_valid(x, func_type)) {
        printf("Результат: f(%.10g) = %.10g\n", x, calc_value(x, func_type));
        return 1;
    }
    printf("Ошибка: x вне области допустимых значений.\n");
    return 0;
}

/* Общий ввод отрезка и шага. */
int read_interval(double* p_start, double* p_end, double* p_step) {
    printf("Введите xn, xk и шаг h: ");
    if (!read_double(p_start) || !read_double(p_end) || !read_double(p_step)) {
        printf("Ошибка ввода параметров.\n");
        return 0;
    }
    if (*p_step <= 0.0 || *p_start >= *p_end) {
        printf("Ошибка: шаг должен быть > 0, xn < xk.\n");
        return 0;
    }
    return 1;
}

/* Табулирование на выбранном промежутке. */
int process_tabulation(int func_type) {
    int interval_type, i;
    double x_start, x_end, step, x, next;
    if (!read_interval(&x_start, &x_end, &step)) {
        return 0;
    }
    printf("Тип промежутка:\n1. [xn, xk]\n2. (xn, xk)\n"
        "3. [xn, xk)\n4. (xn, xk]\nВыбор: ");
    if (!read_int(&interval_type) || interval_type < 1 || interval_type > 4) {
        printf("Ошибка: неверный тип промежутка.\n");
        return 0;
    }
    printf("--------------------------------\n|     x     |      f(x)       |\n"
        "--------------------------------\n");
    i = (interval_type == 2 || interval_type == 4) ? 1 : 0;
    for (;;) {
        x = get_point(x_start, x_end, step, i);
        if (((interval_type == 1 || interval_type == 4) && x > x_end) ||
            ((interval_type == 2 || interval_type == 3) && x >= x_end)) {
            break;
        }
        if (is_valid(x, func_type)) {
            printf("| %10.6f | %14.10g |\n", x, calc_value(x, func_type));
        }
        else {
            printf("| %10.6f |     ERROR     |\n", x);
        }
        if (x == x_end) {
            break;
        }
        next = get_point(x_start, x_end, step, i + 1);
        if (next == x) {
            printf("Ошибка: шаг слишком мал для изменения x.\n");
            printf("--------------------------------\n");
            return 0;
        }
        i++;
    }
    printf("--------------------------------\n");
    return 1;
}

/* Построение текстового графика. */
int process_graph() {
    int func_type = read_function_type();
    int i, j, row, found = 0;
    int valid[SCREEN_WIDTH];
    double x_start, x_end, x, y, ymin = 0.0, ymax = 0.0;
    double y_values[SCREEN_WIDTH];
    char screen[SCREEN_HEIGHT][SCREEN_WIDTH];
    if (!func_type) {
        return 0;
    }
    printf("Введите xn и xk: ");
    if (!read_double(&x_start) || !read_double(&x_end) || x_start >= x_end) {
        printf("Ошибка границ.\n");
        return 0;
    }
    for (i = 0; i < SCREEN_HEIGHT; i++) {
        for (j = 0; j < SCREEN_WIDTH; j++) {
            screen[i][j] = ' ';
        }
    }
    for (i = 0; i < SCREEN_WIDTH; i++) {
        x = x_start + i * (x_end - x_start) / (SCREEN_WIDTH - 1);
        valid[i] = is_valid(x, func_type);
        if (valid[i]) {
            y_values[i] = calc_value(x, func_type);
            y = y_values[i];
            if (!found) {
                ymin = y;
                ymax = y;
                found = 1;
            }
            else {
                if (y < ymin) {
                    ymin = y;
                }
                if (y > ymax) {
                    ymax = y;
                }
            }
        }
    }
    if (!found) {
        printf("Нет данных для построения.\n");
        return 0;
    }
    if (ymax == ymin) {
        ymax += 1.0;
    }
    for (i = 0; i < SCREEN_WIDTH; i++) {
        if (valid[i]) {
            row = (int)((ymax - y_values[i]) / (ymax - ymin) * (SCREEN_HEIGHT - 1));
            if (row >= 0 && row < SCREEN_HEIGHT) {
                screen[row][i] = '*';
            }
        }
    }
    printf("\nГрафик на [%.10g, %.10g]:\n", x_start, x_end);
    for (i = 0; i < SCREEN_HEIGHT; i++) {
        for (j = 0; j < SCREEN_WIDTH; j++) {
            putchar(screen[i][j]);
        }
        putchar('\n');
    }
    return 1;
}

/* Три режима вычисления функций. */
int process_subtask_2() {
    int sub_choice, func_type, n, i;
    double x, xmin, xmax, dx;
    printf("\n--- ПОДЗАДАЧА 2 ---\n"
        "1. Для заданного набора значений x\n"
        "2. От xmin с шагом dx (n = 10)\n"
        "3. Для N случайных значений из интервала\nВыбор: ");
    if (!read_int(&sub_choice) || sub_choice < 1 || sub_choice > 3) {
        printf("Ошибка: неверный режим подзадачи 2.\n");
        return 0;
    }
    func_type = read_function_type();
    if (!func_type) {
        return 0;
    }
    if (sub_choice == 1) {
        printf("Количество значений: ");
        if (!read_int(&n) || n <= 0) {
            printf("Ошибка: количество должно быть > 0.\n");
            return 0;
        }
        for (i = 0; i < n; i++) {
            printf("x[%d] = ", i + 1);
            if (!read_double(&x)) {
                printf("Ошибка ввода x.\n");
                return 0;
            }
            print_calculation(x, func_type);
        }
    }
    else if (sub_choice == 2) {
        printf("Введите xmin и dx: ");
        if (!read_double(&xmin) || !read_double(&dx) || dx <= 0.0) {
            printf("Ошибка: неверные xmin или dx (dx > 0).\n");
            return 0;
        }
        for (i = 0; i < FIXED_VALUE_COUNT; i++) {
            print_calculation(xmin + i * dx, func_type);
        }
    }
    else {
        printf("Введите xmin, xmax и N: ");
        if (!read_double(&xmin) || !read_double(&xmax) || !read_int(&n)) {
            printf("Ошибка ввода параметров.\n");
            return 0;
        }
        if (xmin >= xmax || n <= 0) {
            printf("Ошибка: требуется xmin < xmax и N > 0.\n");
            return 0;
        }
        srand((unsigned int)time(0));
        for (i = 0; i < n; i++) {
            x = xmin + (rand() / (double)RAND_MAX) * (xmax - xmin);
            print_calculation(x, func_type);
        }
    }
    return 1;
}

/* Перенос первого минимума массива в конец. */
int process_array() {
    int n, i, min_idx, temp;
    int* arr;
    printf("Введите количество элементов (до %d): ", ARRAY_MAX_SIZE);
    if (!read_int(&n) || n <= 0 || n > ARRAY_MAX_SIZE) {
        printf("Ошибка: некорректное количество элементов.\n");
        return 0;
    }
    arr = malloc(n * sizeof(int));
    if (!arr) {
        printf("Ошибка выделения памяти.\n");
        return 0;
    }
    printf("Введите %d элементов:\n", n);
    for (i = 0; i < n; i++) {
        if (!read_int(&arr[i])) {
            printf("Ошибка ввода элемента массива.\n");
            free(arr);
            return 0;
        }
    }
    min_idx = 0;
    for (i = 1; i < n; i++) {
        if (arr[i] < arr[min_idx]) {
            min_idx = i;
        }
    }
    temp = arr[min_idx];
    for (i = min_idx; i < n - 1; i++) {
        arr[i] = arr[i + 1];
    }
    arr[n - 1] = temp;
    printf("Массив после обработки: ");
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
    free(arr);
    return 1;
}

/* Чтение аргументов из input.txt. */
int process_file_read(int func_type) {
    int read_result;
    double x;
    FILE* pf = fopen("input.txt", "r");
    if (!pf) {
        printf("Файл input.txt не найден.\n");
        return 0;
    }
    printf("Результаты из файла:\n");
    read_result = fscanf(pf, "%lf", &x);
    while (read_result == 1) {
        if (!is_number_allowed(x)) {
            printf("Ошибка: недопустимое число в input.txt.\n");
        }
        else if (is_valid(x, func_type)) {
            printf("x = %.10g, f(x) = %.10g\n", x, calc_value(x, func_type));
        }
        else {
            printf("x = %.10g, Ошибка ОДЗ.\n", x);
        }
        read_result = fscanf(pf, "%lf", &x);
    }
    if (read_result != EOF) {
        printf("Ошибка: неверная запись в input.txt.\n");
    }
    fclose(pf);
    return read_result == EOF;
}

/* Запись допустимых точек таблицы в output.txt. */
int process_file_write(int func_type) {
    int i, found = 0;
    double x_start, x_end, step, x, next;
    FILE* pf;
    if (!read_interval(&x_start, &x_end, &step)) {
        return 0;
    }
    pf = fopen("output.txt", "w");
    if (!pf) {
        printf("Ошибка создания файла.\n");
        return 0;
    }
    for (i = 0; ; i++) {
        x = get_point(x_start, x_end, step, i);
        if (x > x_end) {
            break;
        }
        if (is_valid(x, func_type)) {
            fprintf(pf, "%.10g %.10g\n", x, calc_value(x, func_type));
            found = 1;
        }
        if (x == x_end) {
            break;
        }
        next = get_point(x_start, x_end, step, i + 1);
        if (next == x) {
            printf("Ошибка: шаг слишком мал для изменения x.\n");
            fclose(pf);
            if (!found) {
                remove("output.txt");
            }
            return 0;
        }
    }
    fclose(pf);
    if (!found) {
        remove("output.txt");
        printf("Допустимых значений нет, файл не создан.\n");
        return 0;
    }
    printf("Данные записаны в output.txt.\n");
    return 1;
}

/* Поиск максимума функции на отрезке. */
int process_find_max(int func_type) {
    int i, found = 0;
    double x_start, x_end, step, x, next, y, max_val = 0.0;
    if (!read_interval(&x_start, &x_end, &step)) {
        return 0;
    }
    for (i = 0; ; i++) {
        x = get_point(x_start, x_end, step, i);
        if (x > x_end) {
            break;
        }
        if (is_valid(x, func_type)) {
            y = calc_value(x, func_type);
            if (!found || y > max_val) {
                max_val = y;
                found = 1;
            }
        }
        if (x == x_end) {
            break;
        }
        next = get_point(x_start, x_end, step, i + 1);
        if (next == x) {
            printf("Ошибка: шаг слишком мал для изменения x.\n");
            return 0;
        }
    }
    if (found) {
        printf("Максимум: %.10g\n", max_val);
        return 1;
    }
    printf("Допустимых значений не найдено.\n");
    return 0;
}

/* Линейный поиск аргумента по значению функции. */
int process_linear_search(int func_type) {
    int i, found = 0;
    double x_start, x_end, step, x, next, y, target, eps;
    printf("Введите искомое значение f(x) и точность eps: ");
    if (!read_double(&target) || !read_double(&eps) || eps <= 0.0) {
        printf("Ошибка: неверное значение или точность (eps > 0).\n");
        return 0;
    }
    if (!read_interval(&x_start, &x_end, &step)) {
        return 0;
    }
    for (i = 0; ; i++) {
        x = get_point(x_start, x_end, step, i);
        if (x > x_end) {
            break;
        }
        if (is_valid(x, func_type)) {
            y = calc_value(x, func_type);
            if (fabs(y - target) <= eps) {
                printf("Найдено совпадение: x = %.10g, f(x) = %.10g\n", x, y);
                found = 1;
            }
        }
        if (x == x_end) {
            break;
        }
        next = get_point(x_start, x_end, step, i + 1);
        if (next == x) {
            printf("Ошибка: шаг слишком мал для изменения x.\n");
            return 0;
        }
    }
    if (!found) {
        printf("Совпадений не найдено.\n");
    }
    return found;
}

/* Меню дополнительных операций. */
int process_subtask_3() {
    int choice, func_type;
    printf("\n--- ПОДЗАДАЧА 3 ---\n"
        "1. Чтение аргументов из файла\n2. Запись таблицы в файл\n"
        "3. Поиск максимального значения функции\n"
        "4. Линейный поиск аргумента по значению функции\n"
        "5. Индивидуальное задание (массив)\n6. Завершение работы\nВыбор: ");
    if (!read_int(&choice)) {
        printf("Ошибка ввода пункта меню.\n");
        return 0;
    }
    if (choice == 6) {
        printf("Завершение работы.\n");
        return 1;
    }
    if (choice < 1 || choice > 6) {
        printf("Ошибка: неверный пункт меню.\n");
        return 0;
    }
    if (choice == 5) {
        process_array();
        return 0;
    }
    func_type = read_function_type();
    if (!func_type) {
        return 0;
    }
    if (choice == 1) {
        process_file_read(func_type);
    }
    else if (choice == 2) {
        process_file_write(func_type);
    }
    else if (choice == 3) {
        process_find_max(func_type);
    }
    else {
        process_linear_search(func_type);
    }
    return 0;
}