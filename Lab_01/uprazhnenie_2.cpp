#include "factorial.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

std::mutex outputMutex;

void Func(std::string name)
{
    const long long sum = CalculateFactorialSum();

    // Мьютекс нужен, чтобы строки от двух потоков не смешались в консоли
    const std::lock_guard<std::mutex> lock(outputMutex);
    std::cout << name << " sum: " << sum << '\n';
}

int main()
{
    using std::chrono::steady_clock;
    using Seconds = std::chrono::duration<double>;

    std::cout << "Iterations per call: " << repetitions << '\n';
    std::cout << "Parallel:\n";
    const auto parallelStart = steady_clock::now();
    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    thread1.join();
    thread2.join();
    const Seconds parallelTime = steady_clock::now() - parallelStart;

    std::cout << "Sequential:\n";
    const auto sequentialStart = steady_clock::now();
    Func("t1");
    Func("t2");
    const Seconds sequentialTime = steady_clock::now() - sequentialStart;

    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Parallel elapsed: " << parallelTime.count() << " s\n";
    std::cout << "Sequential elapsed: " << sequentialTime.count() << " s\n";
}
