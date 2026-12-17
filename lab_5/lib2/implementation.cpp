#include "../include/contracts.h"

#include <cmath>
#include <vector>
#include <stdexcept>
#include <algorithm>

float SinIntegral(float A, float B, float e)
{
    if (e <= 0)
        throw std::invalid_argument("Step must be positive");

    if (A > B)
        return -SinIntegral(B, A, e);

    double result = 0.0;

    for (double x = A; x < B; x += e)
    {
        double width = std::min(static_cast<double>(e),
                                static_cast<double>(B) - x);

        double nextX = x + width;

        result += (std::sin(x) + std::sin(nextX)) * width / 2.0;
    }

    return static_cast<float>(result);
}

int PrimeCount(int A, int B)
{
    if (A > B || B < 2)
        return 0;

    if (A < 2)
        A = 2;

    std::vector<bool> isPrime(B + 1, true);

    isPrime[0] = false;
    isPrime[1] = false;

    for (int i = 2; i <= B / i; ++i)
    {
        if (isPrime[i])
        {
            for (int j = i * i; j <= B; j += i)
                isPrime[j] = false;
        }
    }

    int count = 0;

    for (int i = A; i <= B; ++i)
    {
        if (isPrime[i])
            ++count;
    }

    return count;
}