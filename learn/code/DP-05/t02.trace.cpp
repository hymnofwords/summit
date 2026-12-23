#include <iostream>
#include "sevens.hpp"
int main() {
    std::cout << "| Range | f(b) | f(a − 1) | Difference |\n|---|---:|---:|---:|\n";
    long long rows[][2] = {{0, 99}, {70, 79}, {100, 275}, {7, 7}, {0, 0}};
    for (auto& r : rows) {
        long long a = r[0], b = r[1];
        long long up = count_sevens(b, 1), low = a == 0 ? 0 : count_sevens(a - 1, 1);
        std::cout << "| [" << a << ", " << b << "] | " << up << " | " << (a == 0 ? "none (a = 0)" : std::to_string(low))
                  << " | " << up - low << " |\n";
    }
}
