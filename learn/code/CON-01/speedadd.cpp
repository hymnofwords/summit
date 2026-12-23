// CON-01.04 The cheapest possible step: one addition that depends on the previous one.
#include <chrono>
#include <cstdio>
int main() {
    const long long steps = 1000000000;
    auto start = std::chrono::steady_clock::now();
    volatile long long sink = 0;                 // volatile stops the compiler from removing the loop
    long long sum = 0;
    for (long long i = 0; i < steps; i++) sum += i ^ (sum >> 3);
    sink = sum;
    double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
    std::printf("%lld additions in %.2f s, about %.0f million per second (sum %lld)\n", steps, seconds, steps / seconds / 1e6, (long long)sink);
}
