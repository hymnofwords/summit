// CON-01.04 Reading 1,000,000 numbers: plain cin versus cin with the two "fast input" lines.
// Run by hand: readspeed.exe fast < numbers.txt   or   readspeed.exe plain < numbers.txt
#include <chrono>
#include <cstdio>
#include <cstring>
#include <iostream>
int main(int argc, char** argv) {
    if (argc > 1 && std::strcmp(argv[1], "fast") == 0) {
        std::ios::sync_with_stdio(false);
        std::cin.tie(nullptr);
    }
    auto start = std::chrono::steady_clock::now();
    long long x, sum = 0, count = 0;
    while (std::cin >> x) { sum += x; count++; }
    double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::fprintf(stderr, "%s: read %lld numbers in %.3f s (sum %lld)\n", argc > 1 ? argv[1] : "plain", count, s, sum);
}
