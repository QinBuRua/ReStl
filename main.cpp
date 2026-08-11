#include <iostream>

#include "includes/Array.h"

using QinBuRua::ReStl::Array;

int main() {
    Array<int, 4> array{};

    auto it = array.begin();
    it      += 1;
    it      = it + 1;

    std::array<int,4>::iterator

    std::cout << "Hello, World!" << std::endl;
    return 0;
}
