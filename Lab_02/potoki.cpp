#include <chrono>
#include <iomanip>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>

#ifndef BEZ_MUTEX
std::mutex m;
#endif

void Func(std::string name)
{
    long double i = 0;
    const auto end = std::chrono::steady_clock::now() + std::chrono::seconds(1);

    while (std::chrono::steady_clock::now() < end)
    {
        i += 1e-9L;
    }

    // Мьютекс защищает только вывод строки. У каждого потока своё число i
#ifndef BEZ_MUTEX
    m.lock();
#endif
    std::cout << name << ": " << i << std::endl;
#ifndef BEZ_MUTEX
    m.unlock();
#endif
}

int main()
{
    std::cout << std::fixed << std::setprecision(9);

    std::thread thread1(Func, "t1");
    std::thread thread2(Func, "t2");
    std::thread thread3(Func, "t3");
    thread1.join();
    thread2.join();
    thread3.join();
}
