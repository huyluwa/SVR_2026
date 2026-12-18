#include <algorithm>
#include <chrono>
#include <iostream>
#include <mutex>
#include <semaphore>
#include <string>
#include <thread>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
//семафор    
using Clock = std::chrono::steady_clock;
using namespace std::chrono_literals;

constexpr int eating_limit = 10000;

class SemaphoreMutex
{
public:
    void lock() { semaphore.acquire(); }
    void unlock() { semaphore.release(); }

private:
    std::binary_semaphore semaphore{1};
};

struct Coefficients
{
    int gluttony;
    int efficiency_factor;
};

struct Glutton
{
    int dish = 3000;
    int eaten = 0;
    bool can_eat = false;
};

struct Table
{
    Glutton gluttons[3];
    SemaphoreMutex mutex;
    std::string result;
    Clock::time_point deadline;
    int alive = 3;
    int turns_left = 0;

    void eat(int index, int gluttony);
    void cook(int efficiency_factor);
};

void Table::eat(int index, int gluttony)
{
    std::unique_lock lock(mutex);
    auto& glutton = gluttons[index];

    while (result.empty() && glutton.eaten <= eating_limit)
    {
        if (glutton.can_eat && Clock::now() < deadline)
        {
            const int portion = std::min(gluttony, glutton.dish);
            glutton.dish -= portion;
            glutton.eaten += portion;
            glutton.can_eat = false;
            --turns_left;

            if (glutton.dish == 0)
            {
                result = "Кука уволили";
            }
            else if (glutton.eaten > eating_limit)
            {
                --alive;
                if (alive == 0)
                {
                    result = "Кук не получил зарплату";
                }
            }
        }

        lock.unlock();
        std::this_thread::yield();
        lock.lock();
    }
}

void Table::cook(int efficiency_factor)
{
    std::unique_lock lock(mutex);
    auto next_round = Clock::now();
    deadline = next_round + 5s;

    while (result.empty())
    {
        const auto now = Clock::now();
        if (now >= deadline)
        {
            result = "Кук уволился сам";
            return;
        }
        if (turns_left == 0 && now >= next_round)
        {
            next_round = now + 100ms;
            turns_left = alive;
            for (auto& glutton : gluttons)
            {
                glutton.dish += efficiency_factor;
                glutton.can_eat = glutton.eaten <= eating_limit;
            }
        }

        lock.unlock();
        std::this_thread::yield();
        lock.lock();
    }
}

int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    const Coefficients scenarios[] = {{2000, 1000}, {2500, 2500}, {100, 100}};
    std::cout << "1:Кука уволили\n"
                 "2:Кук не получил зарплату\n"
                 "3:Кук уволился сам\n"
                 "Выберите сценарий (1-3): ";
    int choice;
    if (!(std::cin >> choice) || choice < 1 || choice > 3)
    {
        std::cerr << "Нужно указать номер сценария от 1 до 3.\n";
        return 1;
    }

    const auto [gluttony, efficiency_factor] = scenarios[choice - 1];
    std::cout << "gluttony = " << gluttony << ", efficiency_factor = " << efficiency_factor << '\n';

    Table table;
    std::thread first(&Table::eat, &table, 0, gluttony);
    std::thread second(&Table::eat, &table, 1, gluttony);
    std::thread third(&Table::eat, &table, 2, gluttony);
    std::thread cook_thread(&Table::cook, &table, efficiency_factor);
    cook_thread.join();
    first.join();
    second.join();
    third.join();

    for (int i = 0; i < 3; ++i)
    {
        const auto& glutton = table.gluttons[i];
        std::cout << "Толстяк " << i + 1 << " сьел " << glutton.eaten
                  << ", на тарелке осталось: " << glutton.dish << '\n';
    }
    std::cout << table.result << '\n';
}
