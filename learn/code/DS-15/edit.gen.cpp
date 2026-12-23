#include <iostream>
#include <string>
#include "gen.hpp"
int main(int, char** argv) {
    Rng r(argv[1]);
    auto word = [&](long long len) {
        std::string w;
        while (len--) w += static_cast<char>('a' + r.get(0, 3));
        return w;
    };
    long long n = r.get(1, 8), q = r.get(1, 25);
    std::cout << word(n) << ' ' << q << '\n';
    for (int i = 0; i < q; ++i) {
        long long c = r.get(0, 4);
        if (c == 0) {
            long long k = r.get(1, 4);
            std::cout << "I " << r.get(0, n) << ' ' << word(k) << '\n';
            n += k;
            continue;
        }
        long long pos = r.get(0, n), len = r.get(0, n - pos);
        if (c == 1) {
            std::cout << "D " << pos << ' ' << len << '\n';
            n -= len;
        } else if (c == 2) std::cout << "M " << pos << ' ' << len << ' ' << r.get(0, n - len) << '\n';
        else std::cout << (c == 3 ? "R " : "P ") << pos << ' ' << len << '\n';
    }
}
