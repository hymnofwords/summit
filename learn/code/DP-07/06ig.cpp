#include <algorithm>
#include <iostream>
#include <random>
#include <string>
int main(int, char** argv) {
    std::mt19937 rng(std::stoul(argv[1]));
    auto word = [&](int n) { std::string s; while (n--) s += static_cast<char>('a' + rng() % 2); return s; };
    std::string a = word(1 + rng() % 7), b = word(1 + rng() % 7), c;
    std::size_t i = 0, j = 0;
    while (i < a.size() || j < b.size())
        if (j == b.size() || (i < a.size() && rng() % 2)) c += a[i++]; else c += b[j++];
    if (rng() % 2) std::shuffle(c.begin(), c.end(), rng);
    if (rng() % 8 == 0) c += 'a';
    std::cout << a << ' ' << b << ' ' << c << '\n';
}
