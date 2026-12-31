#include "Utils.hpp"

#include <fstream>
#include <sstream>
#include <string>

std::string LoadTextFile(const char *filePath)
{
    std::ifstream file(filePath);
    if (!file.is_open())
        return {};

    std::stringstream stream;
    stream << file.rdbuf();

    return stream.str();
}
