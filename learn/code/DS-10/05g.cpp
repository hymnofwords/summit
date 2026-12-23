#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    int q = 1 + rng() % 60;
    auto val = [&] { return static_cast<int>(rng() % 15) - 7; };
    std::cout << q << '\n';
    while (q--) {
        int type = 1 + rng() % 7;
        if (type > 5) type = 1;
        std::cout << type << ' ';
        if (type <= 2) std::cout << val();
        else if (type <= 4) std::cout << static_cast<int>(rng() % 14) - 1;
        else std::cout << val() << ' ' << val();
        std::cout << '\n';
    }
}
