#include "../include/contracts.h"

#include <iostream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <dlfcn.h>

using SinIntegralFunc = float (*)(float, float, float);
using PrimeCountFunc = int (*)(int, int);

struct Library
{
    void* handle = nullptr;

    SinIntegralFunc sinIntegral = nullptr;
    PrimeCountFunc primeCount = nullptr;
};

bool loadLibrary(Library& library, const char* path)
{
    library.handle = dlopen(path, RTLD_LAZY);

    if (!library.handle)
    {
        std::cerr << "dlopen error: " << dlerror() << '\n';
        return false;
    }

    dlerror();

    library.sinIntegral =
        reinterpret_cast<SinIntegralFunc>(
            dlsym(library.handle, "SinIntegral"));

    const char* error = dlerror();

    if (error)
    {
        std::cerr << "dlsym error: " << error << '\n';
        dlclose(library.handle);
        library = Library{};
        return false;
    }

    library.primeCount =
        reinterpret_cast<PrimeCountFunc>(
            dlsym(library.handle, "PrimeCount"));

    error = dlerror();

    if (error)
    {
        std::cerr << "dlsym error: " << error << '\n';
        dlclose(library.handle);
        library = Library{};
        return false;
    }

    return true;
}

void unloadLibrary(Library& library)
{
    if (library.handle)
        dlclose(library.handle);

    library = Library{};
}

int main()
{
    Library library;

    int currentImplementation = 1;

    if (!loadLibrary(library, "./lib1/libimpl1.so"))
    {
        std::cerr << "Cannot load initial library\n";
        return 1;
    }

    std::cout << "Program 2: Runtime library loading\n";
    std::cout << "Current implementation: 1\n";

    std::string line;

    while (true)
    {
        std::cout << "\nEnter command "
                  << "(0 - switch, 1 - integral, 2 - prime count): ";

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
        {
            int nextImplementation = (currentImplementation == 1) ? 2 : 1;

            const char* path = (nextImplementation == 1)
                ? "./lib1/libimpl1.so"
                : "./lib2/libimpl2.so";

            Library newLibrary;

            if (loadLibrary(newLibrary, path))
            {
                unloadLibrary(library);

                library = newLibrary;
                currentImplementation = nextImplementation;

                std::cout << "Switched to implementation "
                          << currentImplementation << '\n';
            }
            else
            {
                std::cout << "Switch failed. Previous implementation "
                             "is still active.\n";
            }

            continue;
        }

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
                          << library.sinIntegral(A, B, e) << '\n';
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
                          << library.primeCount(A, B) << '\n';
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

    unloadLibrary(library);

    return 0;
}