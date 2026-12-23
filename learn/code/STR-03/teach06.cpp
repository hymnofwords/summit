#include <iostream>
#include "str3.hpp"

int main() {
    for (const char* word : {"cabab", "bacab", "zzz"}) {
        std::cout << min_rotation(word) << " " << canonical(word) << "\n";
    }
}
