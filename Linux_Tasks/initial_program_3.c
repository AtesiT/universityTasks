#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/time.h>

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

void *calculateCubes(void *arg) {
    CubeCalculationArgs *args = (CubeCalculationArgs *)arg;
    int sum_of_cubes = 0;

    struct timeval start_time, end_time;
    gettimeofday(&start_time, NULL); // Записываем начальное время

    // Подсчет суммы кубов чисел в заданном диапазоне
    for (int i = args->start; i <= args->end; ++i) {
        int cube = i * i * i;
        sum_of_cubes += cube;
    }

    gettimeofday(&end_time, NULL); // Записываем конечное время
    args->sum = sum_of_cubes;
    // Рассчитываем затраченное время в миллисекундах
    args->time_taken = ((end_time.tv_sec - start_time.tv_sec) * 1000.0) + ((end_time.tv_usec - start_time.tv_usec) / 1000.0);

    pthread_exit(NULL);
}

void *sieveOfEratosthenes(void *arg) {
    SieveArgs *args = (SieveArgs *)arg;
    int a = args->limit;

    struct timeval start_time, end_time;
    gettimeofday(&start_time, NULL); // Записываем начальное время

    // Решето Эратосфена для поиска простых чисел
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

    gettimeofday(&end_time, NULL); // Записываем конечное время
    args->time_taken = ((end_time.tv_sec - start_time.tv_sec) * 1000.0) + ((end_time.tv_usec - start_time.tv_usec) / 1000.0);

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
    int a = 100; // Число для алгоритма решето Эратосфена
    int n = 9;   // Начальное число для подсчета кубов
    int n1 = 10;  // Конечное число для подсчета кубов

    pthread_t sieve_thread, cubes_thread;

    SieveArgs sieve_args = { a, 0.0 };
    CubeCalculationArgs cubes_args = { n, n1, 0, 0.0 };

    // Создаем потоки для выполнения функций
    pthread_create(&sieve_thread, NULL, sieveOfEratosthenes, (void *)&sieve_args);
    pthread_create(&cubes_thread, NULL, calculateCubes, (void *)&cubes_args);

    // Ожидаем завершения потоков
    pthread_join(sieve_thread, NULL);
    pthread_join(cubes_thread, NULL);

    // Выводим результаты
    printf("Сумма кубов чисел от %d до %d равна: %d\n", n, n1, cubes_args.sum);
    printf("Затраченное время на алгоритм решето Эратосфена: %lf миллисекунд\n", sieve_args.time_taken);
    printf("Затраченное время на подсчет кубов чисел: %lf миллисекунд\n", cubes_args.time_taken);

    return 0;
}