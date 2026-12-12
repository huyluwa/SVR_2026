#include <functional>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>

int coins = 101;
int Bob_coins = 0;
int Tom_coins = 0;
int cemetery_coin = 0;
std::mutex m;

void coin_sharing(std::string name, int& thief_coins, int& companion_coins)
{
    while (true)
    {
        {
            const std::lock_guard<std::mutex> lock(m);
            if (coins == cemetery_coin)
            {
                return;
            }

            // При равных карманах ходит Боб. Если Боб впереди, ходит Том.
            if (thief_coins < companion_coins ||
                (thief_coins == companion_coins && name == "Bob"))
            {
                --coins;
                ++thief_coins;
                std::cout << name << " takes 1 | Bob: " << Bob_coins
                          << " | Tom: " << Tom_coins << " | Bag: " << coins << '\n';
            }
        }

        // Отдаём процессор после освобождения мьютекса, чтобы второй поток мог взять монетку
        std::this_thread::yield();
    }
}

int main()
{
    std::cout << "Number of coins (Enter = 101): ";
    std::string line;
    std::getline(std::cin, line);
    if (!line.empty())
    {
        std::istringstream input(line);
        char extra;
        if (!(input >> coins) || coins < 0 || (input >> extra))
        {
            std::cerr << "Enter a non-negative whole number.\n";
            return 1;
        }
    }

    // Нечётный остаток оставляем в мешке до завершения обоих потоков
    cemetery_coin = coins % 2;
    std::cout << '\n';

    std::thread bob(coin_sharing, "Bob", std::ref(Bob_coins), std::ref(Tom_coins));
    std::thread tom(coin_sharing, "Tom", std::ref(Tom_coins), std::ref(Bob_coins));
    bob.join();
    tom.join();

    const int dead_man_coins = coins;
    coins = 0;
    std::cout << "Final | Bob: " << Bob_coins << " | Tom: " << Tom_coins
              << " | Dead man: " << dead_man_coins << " | Bag: " << coins
              << " | Total: " << Bob_coins + Tom_coins + dead_man_coins + coins << '\n';
}
