// S10: hand example, comparison on random messages, timing. Build and run:
//   g++ -std=c++20 -O2 -Wall -Wextra book.cpp -o book && ./book
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <random>

#include "book.hpp"

// [region messages]
struct Msg { bool add; std::uint32_t id; Side side; std::int32_t price, qty; };

std::vector<Msg> make(std::uint64_t seed, std::uint32_t n, std::int32_t width, unsigned cancel_percent) {
    std::mt19937_64 rng(seed);
    std::vector<Msg> out;
    std::int32_t mid = 1000;
    std::uint32_t id = 0;
    while (out.size() < n) {
        if (id > 0 && rng() % 100 < cancel_percent) {
            const auto back = static_cast<std::uint32_t>(rng() % std::min<std::uint32_t>(id, 2000));
            out.push_back({false, id - 1 - back, Side::Buy, 0, 0});          // often already gone
            continue;
        }
        if (rng() % 50 == 0) mid += static_cast<std::int32_t>(rng() % 3) - 1;
        mid = std::clamp(mid, 200, 1800);
        const Side s = rng() % 2 ? Side::Buy : Side::Sell;
        const auto away = static_cast<std::int32_t>(rng() % static_cast<unsigned>(width)) - 2;  // sometimes crosses
        out.push_back({true, id++, s, s == Side::Buy ? mid - away : mid + away, static_cast<std::int32_t>(1 + rng() % 9)});
    }
    return out;
}
// [endregion]

// [region compare]
long first_difference(const std::vector<Msg>& msgs) {     // -1 = none
    SimpleBook a;
    FastBook b(1, 2000, static_cast<std::uint32_t>(msgs.size()));
    std::vector<Fill> fa, fb;
    for (std::size_t i = 0; i < msgs.size(); ++i) {
        const Msg& m = msgs[i];
        fa.clear();
        fb.clear();
        bool same = true;
        if (m.add) {
            a.add(m.id, m.side, m.price, m.qty, fa);
            b.add(m.id, m.side, m.price, m.qty, fb);
        } else {
            same = a.cancel(m.id) == b.cancel(m.id);
        }
        const Top bid = b.best(Side::Buy), ask = b.best(Side::Sell);
        if (!same || fa != fb || a.best(Side::Buy) != bid || a.best(Side::Sell) != ask) return static_cast<long>(i);
        assert(bid.qty == 0 || ask.qty == 0 || bid.price < ask.price);     // never crossed
    }
    return -1;
}
// [endregion]

template <class Book>
void time_it(const char* name, Book& book, const std::vector<Msg>& msgs) {
    using Clock = std::chrono::steady_clock;
    std::vector<Fill> out;
    out.reserve(1000);
    long long check = 0;
    std::vector<double> batches;
    const std::size_t size = 200;
    for (std::size_t i = 0; i + size <= msgs.size(); i += size) {
        const auto start = Clock::now();
        for (std::size_t k = i; k < i + size; ++k) {
            const Msg& m = msgs[k];
            out.clear();
            if (m.add) book.add(m.id, m.side, m.price, m.qty, out); else book.cancel(m.id);
            for (const Fill& f : out) check += f.qty;
        }
        batches.push_back(std::chrono::duration<double, std::nano>(Clock::now() - start).count() / size);
    }
    double sum = 0;
    for (double x : batches) sum += x;
    std::sort(batches.begin(), batches.end());
    std::printf("%-10s mean %4.0f ns  p50 %4.0f  p99 %4.0f a message; shares traded %lld\n", name, sum / static_cast<double>(batches.size()),
                batches[batches.size() / 2], batches[batches.size() * 99 / 100], check);
}

int main() {
    // The example worked by hand in lesson 1
    std::vector<Fill> f;
    SimpleBook s;
    FastBook q(1, 200, 100);
    auto both = [&](std::uint32_t id, Side side, std::int32_t price, std::int32_t qty) {
        std::vector<Fill> g;
        f.clear();
        s.add(id, side, price, qty, f);
        q.add(id, side, price, qty, g);
        assert(f == g);
    };
    both(1, Side::Sell, 101, 5);
    both(2, Side::Sell, 100, 4);
    both(3, Side::Sell, 100, 6);
    both(4, Side::Buy, 100, 7);
    assert((f == std::vector<Fill>{{4, 2, 100, 4}, {4, 3, 100, 3}}));
    assert(s.cancel(3) && q.cancel(3) && !s.cancel(2) && !q.cancel(2));
    both(5, Side::Buy, 102, 8);
    assert((f == std::vector<Fill>{{5, 1, 101, 5}}));
    assert((s.best(Side::Buy) == Top{102, 3}) && s.best(Side::Sell) == Top{});

    std::uint64_t compared = 0;
    for (std::uint64_t seed = 1; seed <= 200; ++seed) {
        const auto msgs = make(seed, 5'000, seed % 2 ? 6 : 40, seed % 3 ? 45 : 10);
        const long bad = first_difference(msgs);
        if (bad >= 0) std::printf("seed %llu differs at message %ld\n", static_cast<unsigned long long>(seed), bad);
        assert(bad < 0);
        compared += msgs.size();
    }
    std::printf("compared %llu messages in 200 runs: no difference\n", static_cast<unsigned long long>(compared));

    const auto msgs = make(99, 2'000'000, 40, 45);
    SimpleBook slow;
    FastBook fast(1, 2000, 2'000'000);
    time_it("SimpleBook", slow, msgs);
    time_it("FastBook", fast, msgs);
    std::puts("S10 book PASS");
}
