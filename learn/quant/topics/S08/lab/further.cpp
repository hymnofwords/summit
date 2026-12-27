// S08, going further: how far away is the memory? Build and run:
//   g++ -std=c++20 -O2 -Wall -Wextra further.cpp -o further && ./further
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>

template <class F>
double best_ns(F f, int runs = 7) {
    double best = 1e18;
    for (int i = 0; i < runs; ++i) {
        const auto t = std::chrono::steady_clock::now();
        f();
        best = std::min(best, std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - t).count());
    }
    return best;
}

// [region chase]
struct Line { std::uint32_t next; std::uint32_t pad[15]; };      // 64 bytes: one cache line

double chase(std::size_t bytes) {                                // ns per step on a random round trip
    std::vector<Line> a(bytes / sizeof(Line));
    std::vector<std::uint32_t> order(a.size());
    std::iota(order.begin(), order.end(), 0u);
    std::shuffle(order.begin() + 1, order.end(), std::mt19937(1));
    for (std::size_t i = 0; i < order.size(); ++i) a[order[i]].next = order[(i + 1) % order.size()];
    const std::size_t steps = 2'000'000;
    std::uint32_t at = 0;
    const double t = best_ns([&] { for (std::size_t i = 0; i < steps; ++i) at = a[at].next; }, 3);
    assert(at < a.size());                                       // the result is used, so the loop stays
    return t / static_cast<double>(steps);
}
// [endregion]

// [region blocks]
constexpr std::size_t n = 2048;

void turn_simple(const std::vector<double>& a, std::vector<double>& b) {
    for (std::size_t i = 0; i < n; ++i)
        for (std::size_t j = 0; j < n; ++j) b[j * n + i] = a[i * n + j];
}

void turn_blocks(const std::vector<double>& a, std::vector<double>& b, std::size_t s) {
    for (std::size_t i0 = 0; i0 < n; i0 += s)
        for (std::size_t j0 = 0; j0 < n; j0 += s)
            for (std::size_t i = i0; i < i0 + s; ++i)
                for (std::size_t j = j0; j < j0 + s; ++j) b[j * n + i] = a[i * n + j];
}
// [endregion]

int main() {
    std::printf("random steps through memory, ns per step\n");
    for (const std::size_t kb : {16, 64, 256, 1024, 4096, 16384, 65536, 262144}) std::printf("%8zu KB %7.1f\n", kb, chase(kb * 1024));

    std::vector<double> a(n * n), b(n * n), c(n * n);
    std::iota(a.begin(), a.end(), 0.0);
    std::printf("\nturn a table of 2,048 x 2,048 numbers (32 MB), ns per number\n");
    std::printf("  row by row        %5.2f\n", best_ns([&] { turn_simple(a, b); }) / (n * n));
    for (const std::size_t s : {8, 32, 128}) {
        std::printf("  blocks of %3zu     %5.2f\n", s, best_ns([&] { turn_blocks(a, c, s); }) / (n * n));
        assert(b == c);
    }
    std::puts("PASS");
}
