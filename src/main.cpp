#include <iostream>

#include "Core/App.hpp"

int main(int argc, char *argv[])
{
    try {
        App app(argc, argv);
        app.Run();

    } catch (const std::exception &exception) {
        std::cerr << "Error: " << exception.what() << '\n';
        return 1;
    }

    return 0;
}
