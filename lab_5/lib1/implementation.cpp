#include "../include/contracts.h"

#include <cmath>
#include <stdexcept>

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

        result += std::sin(x) * width;
    }

    return static_cast<float>(result);
}

int PrimeCount(int A, int B)
{
    if (A > B || B < 2)
        return 0;

    if (A < 2)
        A = 2;

    int count = 0;

    for (int number = A; number <= B; ++number)
    {
        bool isPrime = true;

        for (int divisor = 2; divisor < number; ++divisor)
        {
            if (number % divisor == 0)
            {
                isPrime = false;
                break;
            }
        }

        if (isPrime)
            ++count;
    }

    return count;
}