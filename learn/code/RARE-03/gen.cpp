#include <algorithm>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
#include <vector>

int main(int, char** argv) {
    std::mt19937 rng((unsigned)std::stoul(argv[1]));
    int n = 2 + rng() % 8;
    int percent = 15 + rng() % 75;
    int top = rng() % 4 == 0 ? 1000000000 : 1 + (int)(rng() % 6);
    std::vector<int> label(n);
    std::iota(label.begin(), label.end(), 0);
    std::shuffle(label.begin(), label.end(), rng);
    std::string body;
    int m = 0;
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            if ((int)(rng() % 100) < percent)
                for (int copy = rng() % 8 == 0 ? 2 : 1; copy > 0; --copy, ++m)
                    body += std::to_string(label[a]) + ' ' + std::to_string(label[b]) + ' ' + std::to_string(1 + rng() % top) + '\n';
    std::cout << n << ' ' << m << '\n' << body;
}
