#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    auto word = [&](int hi) {
        std::string s;
        for (int len = 1 + static_cast<int>(r() % hi); len > 0; --len) s += static_cast<char>('a' + r() % 2);
        return s;
    };
    std::cout << word(6) << " " << word(9) << "\n";
}
