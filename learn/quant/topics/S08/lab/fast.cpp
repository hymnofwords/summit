// S08: measurements shown in the lessons. Build and run:
//   g++ -std=c++20 -O2 -Wall -Wextra fast.cpp -o fast && ./fast
// Times depend on the machine. The checks compare results, never times.
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <list>
#include <numeric>
#include <random>
#include <string>
#include <utility>
#include <vector>

// [region timer]
using Clock = std::chrono::steady_clock;

template <class T>
void keep(const T& value) {                          // "somebody looks at this":
    asm volatile("" : : "g"(&value) : "memory");     // the compiler may not delete it
}

template <class F>
double best_ns(std::size_t items, F work, int rounds = 15) {
    double best = 1e300;
    for (int i = 0; i < rounds; ++i) {
        const auto start = Clock::now();
        work();
        const std::chrono::duration<double, std::nano> took = Clock::now() - start;
        best = std::min(best, took.count());
    }
    return best / static_cast<double>(items);
}
// [endregion]

// [region layout]
struct Tick {                 // 64 bytes: one cache line per tick
    std::int64_t time;
    double price;
    double size;
    char venue[40];
};

struct Ticks {                // the same data, one array per column
    std::vector<std::int64_t> time;
    std::vector<double> price;
    std::vector<double> size;
};
// [endregion]

double sum_rows(const std::vector<Tick>& t) {
    double s = 0;
    for (const Tick& x : t) s += x.price;
    return s;
}
double sum_array(const std::vector<double>& p) {
    double s = 0;
    for (double x : p) s += x;
    return s;
}

// [region copies]
struct Counted {
    static inline int copies = 0, moves = 0;
    std::vector<int> data = std::vector<int>(1000);
    Counted() = default;
    Counted(const Counted& o) : data(o.data) { ++copies; }
    Counted(Counted&& o) noexcept : data(std::move(o.data)) { ++moves; }
    Counted& operator=(const Counted&) = default;
    Counted& operator=(Counted&&) noexcept = default;
};
// [endregion]

// [region template]
struct BuyLow {
    double limit;
    double operator()(double p) const { return p < limit ? 1.0 : 0.0; }
};

template <class Rule>                                   // one version per rule,
double run_template(const std::vector<double>& p, Rule rule) {   // chosen while compiling
    double s = 0;
    for (double x : p) s += rule(x);
    return s;
}

struct RuleBase {
    virtual ~RuleBase() = default;
    virtual double decide(double p) const = 0;           // looked up while running
};
struct BuyLowVirtual final : RuleBase {
    double limit;
    explicit BuyLowVirtual(double l) : limit(l) {}
    double decide(double p) const override { return p < limit ? 1.0 : 0.0; }
};
struct SellHighVirtual final : RuleBase {
    double limit;
    explicit SellHighVirtual(double l) : limit(l) {}
    double decide(double p) const override { return p > limit ? -1.0 : 0.0; }
};
double run_virtual(const std::vector<double>& p, const RuleBase& rule) {
    double s = 0;
    for (double x : p) s += rule.decide(x);
    return s;
}
// [endregion]

// [region branch]
long long count_branch(const std::vector<int>& v) {
    long long s = 0;
    for (int x : v) {
        if (x >= 128) {
            s += x;
            asm volatile("" : : : "memory");   // keeps this a real jump
        }
    }
    return s;
}
long long count_nobranch(const std::vector<int>& v) {
    long long s = 0;
    for (int x : v) s += x >= 128 ? x : 0;     // always adds, sometimes zero
    return s;
}
// [endregion]

int main(int argc, char**) {
    std::mt19937_64 rng(7);
    std::uniform_real_distribution<double> u(90, 110);

    // Lesson 1: layout
    const std::size_t n = 4'000'000;
    std::vector<Tick> rows(n);
    Ticks cols;
    cols.price.resize(n);
    for (std::size_t i = 0; i < n; ++i) rows[i].price = cols.price[i] = u(rng);
    static_assert(sizeof(Tick) == 64);
    assert(sum_rows(rows) == sum_array(cols.price));
    std::printf("sum of 4M prices, ns each:  rows of 64 bytes %.2f   price array %.2f\n",
                best_ns(n, [&] { keep(sum_rows(rows)); }), best_ns(n, [&] { keep(sum_array(cols.price)); }));
    std::vector<std::uint32_t> next(n);
    std::iota(next.begin(), next.end(), 0u);
    for (std::size_t i = n - 1; i > 0; --i) std::swap(next[i], next[rng() % i]);  // one big circle
    auto walk = [&] { std::uint32_t at = 0; for (std::size_t i = 0; i < n; ++i) at = next[at]; keep(at); };
    std::printf("following 4M links in random order: %.1f ns each\n", best_ns(n, walk, 3));
    std::vector<std::uint32_t> small(2000);
    std::iota(small.begin(), small.end(), 0u);
    for (std::size_t i = small.size() - 1; i > 0; --i) std::swap(small[i], small[rng() % i]);
    auto walk_small = [&] { std::uint32_t at = 0; for (std::size_t i = 0; i < 1'000'000; ++i) at = small[at]; keep(at); };
    std::printf("the same in a table of 2,000 links: %.1f ns each\n", best_ns(1'000'000, walk_small, 5));

    // Lesson 2: copies and allocation
    {
        std::vector<Counted> v;
        v.reserve(4);
        Counted c;
        v.push_back(c);                 // copy: c is still needed
        v.push_back(std::move(c));      // move: c is given away
        v.emplace_back();               // built in place
        std::printf("copies %d, moves %d\n", Counted::copies, Counted::moves);
        assert(Counted::copies == 1 && Counted::moves == 1);
    }
    {
        int grown = 0;
        std::vector<int> v;
        const int* where = v.data();
        for (int i = 0; i < 1'000'000; ++i) {
            v.push_back(i);
            if (v.data() != where) { where = v.data(); ++grown; }
        }
        std::printf("1,000,000 push_back without reserve: moved %d times\n", grown);
    }
    const std::size_t m = 200'000;
    auto fresh = [&] { long long s = 0; for (std::size_t i = 0; i < m; ++i) { std::vector<int> b(64); b[i % 64] = 1; s += b[3]; keep(b); } keep(s); };
    auto reused = [&] { long long s = 0; std::vector<int> b(64); for (std::size_t i = 0; i < m; ++i) { std::fill(b.begin(), b.end(), 0); b[i % 64] = 1; s += b[3]; keep(b); } keep(s); };
    std::printf("a buffer of 64 ints per message, ns: new each time %.1f   reused %.1f\n", best_ns(m, fresh), best_ns(m, reused));

    // Lesson 3: templates against virtual calls
    const std::vector<double> p(cols.price.begin(), cols.price.begin() + 100'000);
    const BuyLowVirtual low(100.0);
    const SellHighVirtual high(100.0);
    const RuleBase* hidden = argc > 1 ? static_cast<const RuleBase*>(&high) : &low;   // known only while running
    assert(run_template(p, BuyLow{100.0}) == run_virtual(p, *hidden));
    std::printf("one rule per price, ns:  template %.2f   virtual %.2f\n",
                best_ns(p.size(), [&] { keep(run_template(p, BuyLow{100.0})); }),
                best_ns(p.size(), [&] { keep(run_virtual(p, *hidden)); }));

    // Lesson 4: branches
    std::vector<int> v(1'000'000);
    for (int& x : v) x = static_cast<int>(rng() % 256);
    std::vector<int> sorted = v;
    std::sort(sorted.begin(), sorted.end());
    assert(count_branch(v) == count_nobranch(v) && count_branch(sorted) == count_branch(v));
    std::printf("if, ns each:  random %.2f   sorted %.2f   without a jump %.2f\n",
                best_ns(v.size(), [&] { keep(count_branch(v)); }), best_ns(v.size(), [&] { keep(count_branch(sorted)); }),
                best_ns(v.size(), [&] { keep(count_nobranch(v)); }));
    const double big = 1e16;
    std::printf("(1e16 + 1) - 1e16 = %.0f, (1e16 - 1e16) + 1 = %.0f\n", (big + 1) - big, (big - big) + 1);

    // Lesson 5: what the clock can see, then percentiles over small batches
    double step = 1e300;
    for (int i = 0; i < 1000; ++i) {
        const auto a = Clock::now();
        auto b = Clock::now();
        while (b == a) b = Clock::now();
        step = std::min(step, std::chrono::duration<double, std::nano>(b - a).count());
    }
    std::printf("smallest step of this clock: %.0f ns\n", step);
    const int batch = 100;
    std::vector<double> times;
    times.reserve(20'000);
    std::vector<double> window;
    for (int i = 0; i < 20'000; ++i) {
        const auto a = Clock::now();
        for (int k = 0; k < batch; ++k) window.push_back(p[static_cast<std::size_t>(i)]);   // sometimes has to grow
        keep(window);
        times.push_back(std::chrono::duration<double, std::nano>(Clock::now() - a).count());
    }
    std::sort(times.begin(), times.end());
    auto at = [&](double q) { return times[static_cast<std::size_t>(q * static_cast<double>(times.size() - 1))]; };
    std::printf("100 push_back, ns: p50 %.0f  p99 %.0f  p99.9 %.0f  max %.0f\n", at(.5), at(.99), at(.999), times.back());
    std::puts("S08 fast PASS");
}
