#include "../include/contracts.h"

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>

int main()
{
    std::string line;

    std::cout << "Program 1: Dynamic library (linking)\n";

    while (true)
    {
        std::cout << "\nEnter command (0 - exit, 1 - integral, 2 - prime count): ";

        if (!std::getline(std::cin, line))
            break;

        std::istringstream input(line);

        int command;

        if (!(input >> command))
        {
            std::cout << "Invalid command\n";
            continue;
        }

        if (command == 0)
            break;

        try
        {
            if (command == 1)
            {
                float A, B, e;

                if (!(input >> A >> B >> e))
                {
                    std::cout << "Usage: 1 A B e\n";
                    continue;
                }

                std::cout << "Integral: "
                          << SinIntegral(A, B, e) << '\n';
            }
            else if (command == 2)
            {
                int A, B;

                if (!(input >> A >> B))
                {
                    std::cout << "Usage: 2 A B\n";
                    continue;
                }

                std::cout << "Prime numbers count: "
                          << PrimeCount(A, B) << '\n';
            }
            else
            {
                std::cout << "Unknown command\n";
            }
        }
        catch (const std::exception& e)
        {
            std::cout << "Error: " << e.what() << '\n';
        }
    }

    return 0;
}