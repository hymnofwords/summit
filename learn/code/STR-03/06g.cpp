#include <algorithm>
#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 r(static_cast<unsigned>(std::stoul(argv[1])));
    int n = 1 + static_cast<int>(r() % 8), k = 2 + static_cast<int>(r() % 2);
    std::string a, b;
    for (int i = 0; i < n; ++i) a += static_cast<char>('a' + r() % static_cast<unsigned>(k));
    b = a;
    std::rotate(b.begin(), b.begin() + r() % static_cast<unsigned>(n), b.end());
    if (r() % 2) std::reverse(b.begin(), b.end());
    if (r() % 2) b[r() % static_cast<unsigned>(n)] = static_cast<char>('a' + r() % static_cast<unsigned>(k));
    if (r() % 10 == 0) b += 'a';
    std::cout << a << " " << b << "\n";
}
