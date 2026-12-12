#pragma once

inline constexpr int repetitions = 10'000'000;

inline int Factorial(int number)
{
    int result = 1;
    for (int factor = 2; factor <= number; ++factor)
    {
        result *= factor;
    }
    return result;
}

inline long long CalculateFactorialSum()
{
    // Читаем 10 в каждом повторе, чтобы Release не подставил готовый факториал.
    volatile int number = 10;
    long long sum = 0;
    for (int i = 0; i < repetitions; ++i)
    {
        sum += Factorial(number);
    }
    return sum;
}
