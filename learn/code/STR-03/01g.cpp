#include <iostream>
#include <random>
#include <set>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 8);
    std::set<std::string> w;
    while (static_cast<int>(w.size()) < n) {
        std::string s;
        for (int len = 1 + static_cast<int>(r() % 6); len > 0; --len) s += static_cast<char>('a' + r() % 3);
        w.insert(s);
    }
    std::cout << w.size() << "\n";
    for (auto& s : w) std::cout << s << "\n";
}
