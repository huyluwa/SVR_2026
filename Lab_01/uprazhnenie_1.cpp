#include "factorial.h"
#include <time.h>
#include <iomanip>
#include <iostream>

int main()
{
    const clock_t start = clock();
    const long long sum = CalculateFactorialSum();
    const double seconds = static_cast<double>(clock() - start) / CLOCKS_PER_SEC;

    std::cout << "Iterations: " << repetitions << '\n';
    std::cout << "10! = " << sum / repetitions << '\n';
    std::cout << "Sum: " << sum << '\n';
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "Elapsed (clock): " << seconds << " s\n";
}
