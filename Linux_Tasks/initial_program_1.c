#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <stdbool.h>
#include <windows.h>

typedef struct {
    int start;
    int end;
    int sum;
    double time_taken;
} CubeCalculationArgs;

typedef struct {
    int limit;
    double time_taken;
} SieveArgs;

// Функция для вычисления суммы кубов чисел в заданном диапазоне
void *calculateCubes(void *arg) {
    CubeCalculationArgs *args = (CubeCalculationArgs *)arg;
    int sum_of_cubes = 0;

    LARGE_INTEGER start_time, end_time, frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start_time);

    // Вычисление суммы кубов чисел в заданном диапазоне
    for (int i = args->start; i <= args->end; ++i) {
        int cube = i * i * i;
        sum_of_cubes += cube;
    }

    QueryPerformanceCounter(&end_time);
    args->sum = sum_of_cubes;
    args->time_taken = ((double)(end_time.QuadPart - start_time.QuadPart)) / frequency.QuadPart * 1000.0; // Преобразование в миллисекунды

    pthread_exit(NULL);
}

// Функция для нахождения простых чисел методом решета Эратосфена
void *sieveOfEratosthenes(void *arg) {
    SieveArgs *args = (SieveArgs *)arg;
    int a = args->limit;

    LARGE_INTEGER start_time, end_time, frequency;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start_time);

    // Используем решето Эратосфена для нахождения простых чисел
    int *prime = (int *)malloc((a + 1) * sizeof(int));
    for (int i = 0; i <= a; ++i)
        prime[i] = 1;

    prime[0] = prime[1] = 0;

    for (int p = 2; p * p <= a; ++p) {
        if (prime[p]) {
            for (int i = p * p; i <= a; i += p)
                prime[i] = 0;
        }
    }

    QueryPerformanceCounter(&end_time);
    args->time_taken = ((double)(end_time.QuadPart - start_time.QuadPart)) / frequency.QuadPart * 1000.0; // Преобразование в миллисекунды

    // Вывод простых чисел
    printf("Простые числа от 2 до %d:\n", a);
    for (int i = 2; i <= a; ++i) {
        if (prime[i])
            printf("%d ", i);
    }
    printf("\n");

    free(prime);
    pthread_exit(NULL);
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    int a = 100; // Число для алгоритма решето Эратосфена
    int n = 2;   // Начальное число для подсчета кубов
    int n1 = 10;  // Конечное число для подсчета кубов

    pthread_t sieve_thread, cubes_thread;

    SieveArgs sieve_args = { a, 0.0 };
    CubeCalculationArgs cubes_args = { n, n1, 0, 0.0 };

    // Создание потоков для вычислений
    pthread_create(&sieve_thread, NULL, sieveOfEratosthenes, (void *)&sieve_args);
    pthread_create(&cubes_thread, NULL, calculateCubes, (void *)&cubes_args);

    // Ожидание завершения потоков
    pthread_join(sieve_thread, NULL);
    pthread_join(cubes_thread, NULL);

    // Вывод результатов
    printf("Сумма кубов чисел от %d до %d равна: %d\n", n, n1, cubes_args.sum);
    printf("Затраченное время на алгоритм решето Эратосфена: %lf миллисекунд\n", sieve_args.time_taken);
    printf("Затраченное время на подсчет кубов чисел: %lf миллисекунд\n", cubes_args.time_taken);

    return 0;
}