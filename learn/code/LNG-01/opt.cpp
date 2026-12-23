// LNG-01.04 How much faster does -O2 make a program? Run by hand; it times itself.
// Counts the numbers below 3*10^8 whose digit sum is divisible by 7.
#include <chrono>
#include <cstdio>

int digitSum(long long x) {
    int s = 0;
    while (x > 0) { s += x % 10; x /= 10; }
    return s;
}

int main() {
    auto start = std::chrono::steady_clock::now();
    long long count = 0;
    for (long long x = 0; x < 300000000; x++)
        if (digitSum(x) % 7 == 0) count++;
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("count %lld, %.2f s\n", count, seconds);
}
