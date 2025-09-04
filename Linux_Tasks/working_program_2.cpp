#include <iostream>
#include <thread>
#include <vector>
#include <chrono>
#include <cmath>

// Функция решета Эратосфена для нахождения простых чисел
void sieveOfEratosthenesLinux(int a, double& time_taken) {
    auto start_time = std::chrono::steady_clock::now();

    std::vector<bool> prime(a + 1, true);
    prime[0] = prime[1] = false;

    for (int p = 2; p * p <= a; ++p) {
        if (prime[p]) {
            for (int i = p * p; i <= a; i += p) {
                prime[i] = false;
            }
        }
    }

    auto end_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed_seconds = end_time - start_time;
    time_taken = elapsed_seconds.count() * 1000; // в миллисекундах

    std::cout << "Простые числа от 2 до " << a << ":\n";
    for (int i = 2; i <= a; ++i) {
        if (prime[i]) {
            std::cout << i << " ";
        }
    }
    std::cout << std::endl;
}

// Функция подсчета суммы кубов чисел в заданном диапазоне
void calculateCubesLinux(int n, int n1, int& sum_of_cubes, double& time_taken) {
    auto start_time = std::chrono::steady_clock::now();

    sum_of_cubes = 0;
    for (int i = n; i <= n1; ++i) {
        int cube = i * i * i;
        sum_of_cubes += cube;
    }

    auto end_time = std::chrono::steady_clock::now();
    std::chrono::duration<double> elapsed_seconds = end_time - start_time;
    time_taken = elapsed_seconds.count() * 1000; // в миллисекундах
}

int main() {
    int a = 100;  // Число для алгоритма решето Эратосфена
    int n = 2;    // Начальное число для подсчета кубов
    int n1 = 10;  // Конечное число для подсчета кубов

    int sum_of_cubes = 0;
    double sieve_time = 0.0;
    double cubes_time = 0.0;

    std::thread sieve_thread(sieveOfEratosthenesLinux, a, std::ref(sieve_time));
    std::thread cubes_thread(calculateCubesLinux, n, n1, std::ref(sum_of_cubes), std::ref(cubes_time));

    sieve_thread.join();
    cubes_thread.join();

    std::cout << "Сумма кубов чисел от " << n << " до " << n1 << " равна: " << sum_of_cubes << "\n";
    std::cout << "Затраченное время на алгоритм решето Эратосфена: " << sieve_time << " миллисекунд\n";
    std::cout << "Затраченное время на подсчет кубов чисел: " << cubes_time << " миллисекунд\n";

    return 0;
}