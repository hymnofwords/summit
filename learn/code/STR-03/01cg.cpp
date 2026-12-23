#include <iostream>
#include <random>
#include <set>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    auto word = [&](int hi) {
        std::string s;
        for (int len = 1 + static_cast<int>(r() % hi); len > 0; --len) s += static_cast<char>('a' + r() % 2);
        return s;
    };
    std::set<std::string> w;
    for (int k = 1 + static_cast<int>(r() % 6); k > 0; --k) w.insert(word(4));
    std::cout << w.size() << "\n";
    for (auto& s : w) std::cout << s << "\n";
    std::cout << word(14) << "\n";
}
