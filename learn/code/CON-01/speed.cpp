// CON-01.04 How many simple steps does this computer do in one second?
// Run by hand (it times itself). Each step: one multiply, one add, one remainder.
#include <chrono>
#include <cstdio>
int main() {
    const long long steps = 1000000000;          // 10^9 steps
    auto start = std::chrono::steady_clock::now();
    unsigned long long x = 1;
    for (long long i = 0; i < steps; i++) x = (x * 31 + (unsigned long long)i) % 1000000007ULL;
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("%lld steps in %.2f s, about %.0f million steps per second (checksum %llu)\n", steps, seconds, steps / seconds / 1e6, x);
}
