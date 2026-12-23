// LNG-01.05 How much slower is the checking build? Run by hand; it times itself.
// Fills a vector of 10^7 numbers and adds neighbours many times, all through operator[].
#include <chrono>
#include <cstdio>
#include <vector>

int main() {
    auto start = std::chrono::steady_clock::now();
    const int n = 10000000;
    std::vector<int> a(n);
    for (int i = 0; i < n; i++) a[i] = i % 1000;
    long long total = 0;
    for (int round = 0; round < 20; round++)
        for (int i = 1; i < n; i++) total += a[i] - a[i - 1];
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("total %lld, %.2f s\n", total, seconds);
}
