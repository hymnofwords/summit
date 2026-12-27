// S09: threads, a queue and binary messages. Build and run:
//   g++ -std=c++20 -O2 -Wall -Wextra -pthread threads.cpp -o threads && ./threads
#undef NDEBUG
#include <array>
#include <atomic>
#include <bit>
#include <cassert>
#include <chrono>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <map>
#include <mutex>
#include <optional>
#include <random>
#include <span>
#include <thread>
#include <vector>

// [region mutex]
class Cash {
public:
    explicit Cash(long long start) : cash_(start) {}
    bool reserve(long long amount) {
        const std::lock_guard<std::mutex> lock(m_);   // unlocks on every way out
        if (amount > cash_) return false;
        cash_ -= amount;                              // check and change under one lock
        return true;
    }
    long long left() const {
        const std::lock_guard<std::mutex> lock(m_);
        return cash_;
    }

private:
    mutable std::mutex m_;
    long long cash_;
};
// [endregion]

// [region lost]
long long count_lost(int per_thread) {
    std::atomic<long long> n{0};
    auto work = [&] {
        for (int i = 0; i < per_thread; ++i) n.store(n.load() + 1);   // two steps: another thread fits between
    };
    std::thread a(work), b(work);
    a.join();
    b.join();
    return n.load();
}
long long count_right(int per_thread) {
    std::atomic<long long> n{0};
    auto work = [&] {
        for (int i = 0; i < per_thread; ++i) n.fetch_add(1);          // one step that cannot be split
    };
    std::thread a(work), b(work);
    a.join();
    b.join();
    return n.load();
}
// [endregion]

// [region publish]
struct Shared {
    double price = 0;
    int qty = 0;
    std::atomic<bool> ready{false};
};
void writer(Shared& s) {
    s.price = 101.25;
    s.qty = 300;
    s.ready.store(true, std::memory_order_release);       // everything above is visible ...
}
double reader(Shared& s) {
    while (!s.ready.load(std::memory_order_acquire)) std::this_thread::yield();
    return s.price * s.qty;                               // ... to whoever has seen "true"
}
// [endregion]

// [region spsc]
template <class T, std::size_t N>
class Queue {                                             // one producer thread, one consumer thread
    static_assert(std::has_single_bit(N), "N must be a power of two");

public:
    bool push(const T& x) {                               // only the producer calls this
        const std::size_t t = tail_.load(std::memory_order_relaxed);
        if (t - head_.load(std::memory_order_acquire) == N) return false;   // full: the caller decides
        slots_[t & (N - 1)] = x;
        tail_.store(t + 1, std::memory_order_release);    // publish after writing
        return true;
    }
    std::optional<T> pop() {                              // only the consumer calls this
        const std::size_t h = head_.load(std::memory_order_relaxed);
        if (h == tail_.load(std::memory_order_acquire)) return std::nullopt;
        const T x = slots_[h & (N - 1)];
        head_.store(h + 1, std::memory_order_release);    // free the slot after reading
        return x;
    }

private:
    std::array<T, N> slots_{};
    alignas(64) std::atomic<std::size_t> head_{0};        // own cache line each
    alignas(64) std::atomic<std::size_t> tail_{0};
};
// [endregion]

// [region message]
// Layout on the wire, big-endian, 25 bytes:
//   0 type 'A' | 1 sequence u64 | 9 order id u64 | 17 price u32 (1/10,000) | 21 qty u32
struct Add {
    std::uint64_t seq;
    std::uint64_t id;
    std::uint32_t price;
    std::uint32_t qty;
};

template <class U>
U big_endian(std::span<const std::byte> b, std::size_t at) {
    U v = 0;
    for (std::size_t i = 0; i < sizeof(U); ++i) v = static_cast<U>((v << 8) | std::to_integer<U>(b[at + i]));
    return v;
}

std::optional<Add> parse_add(std::span<const std::byte> b) {
    if (b.size() != 25 || b[0] != std::byte{'A'}) return std::nullopt;   // length first, then content
    return Add{big_endian<std::uint64_t>(b, 1), big_endian<std::uint64_t>(b, 9),
               big_endian<std::uint32_t>(b, 17), big_endian<std::uint32_t>(b, 21)};
}
// [endregion]

// [region gap]
class Sequencer {
public:
    enum class Result { InOrder, Waiting, Old };
    Result accept(std::uint64_t seq) {
        if (seq < next_ || waiting_.contains(seq)) return Result::Old;   // sent twice on purpose
        if (seq > next_) {
            waiting_[seq] = true;                                        // a hole: ask for next_
            return Result::Waiting;
        }
        ++next_;
        while (!waiting_.empty() && waiting_.begin()->first == next_) {
            waiting_.erase(waiting_.begin());
            ++next_;
        }
        return Result::InOrder;
    }
    std::uint64_t next() const { return next_; }
    bool complete() const { return waiting_.empty(); }

private:
    std::uint64_t next_ = 1;
    std::map<std::uint64_t, bool> waiting_;
};
// [endregion]

template <class U>
void put(std::vector<std::byte>& out, U v) {
    for (int s = static_cast<int>(sizeof(U)) * 8 - 8; s >= 0; s -= 8) out.push_back(static_cast<std::byte>(v >> s));
}

// [region replay]
std::uint64_t fingerprint(const std::vector<Add>& all) {
    std::uint64_t h = 1469598103934665603ULL;
    for (const Add& a : all)
        for (std::uint64_t x : {a.seq, a.id, std::uint64_t{a.price}, std::uint64_t{a.qty}}) h = (h ^ x) * 1099511628211ULL;
    return h;
}

std::uint64_t through_queue(const std::vector<Add>& in, unsigned seed) {
    Queue<Add, 256> q;
    std::thread producer([&] {
        std::mt19937 rng(seed);
        for (const Add& a : in) {
            while (!q.push(a)) std::this_thread::yield();
            if (rng() % 512 == 0) std::this_thread::yield();      // disturb the timing
        }
    });
    std::vector<Add> out;
    out.reserve(in.size());
    while (out.size() < in.size()) {
        if (const auto x = q.pop()) out.push_back(*x);
        else std::this_thread::yield();
    }
    producer.join();
    return fingerprint(out);
}
// [endregion]

int main() {
    // Lesson 1
    const long long lost = count_lost(1'000'000);
    std::printf("two threads, 1,000,000 each: load+store %lld, fetch_add %lld\n", lost, count_right(1'000'000));
    assert(lost <= 2'000'000 && count_right(1'000'000) == 2'000'000);
    Cash cash(1'000);
    std::atomic<int> accepted{0};
    {
        std::vector<std::thread> t;
        for (int i = 0; i < 8; ++i)
            t.emplace_back([&] { for (int k = 0; k < 50; ++k) if (cash.reserve(80)) ++accepted; });
        for (auto& x : t) x.join();
    }
    std::printf("8 threads want 80 each time from 1,000: accepted %d, left %lld\n", accepted.load(), cash.left());
    assert(accepted == 12 && cash.left() == 40);

    // Lesson 2
    for (int i = 0; i < 200; ++i) {
        Shared s;
        std::thread w([&] { writer(s); });
        assert(reader(s) == 101.25 * 300);
        w.join();
    }

    // Lesson 4
    std::vector<std::byte> wire{std::byte{'A'}};
    put<std::uint64_t>(wire, 42);
    put<std::uint64_t>(wire, 7'000'000'001ULL);
    put<std::uint32_t>(wire, 1'012'500);
    put<std::uint32_t>(wire, 300);
    const auto a = parse_add(wire);
    assert(wire.size() == 25 && a && a->seq == 42 && a->id == 7'000'000'001ULL && a->price == 1'012'500 && a->qty == 300);
    std::printf("price bytes:");
    for (std::size_t i = 17; i < 21; ++i) std::printf(" %02X", std::to_integer<unsigned>(wire[i]));
    std::uint32_t raw = 0;
    std::memcpy(&raw, wire.data() + 17, 4);
    std::printf(" = %u; read in the wrong order: %u\n", a->price, raw);
    wire.pop_back();
    assert(!parse_add(wire));
    Sequencer s;
    using R = Sequencer::Result;
    assert(s.accept(1) == R::InOrder && s.accept(2) == R::InOrder && s.accept(4) == R::Waiting && s.accept(5) == R::Waiting);
    assert(s.next() == 3 && !s.complete() && s.accept(2) == R::Old && s.accept(3) == R::InOrder && s.next() == 6 && s.complete());

    // Lessons 3 and 5
    std::mt19937_64 rng(3);
    std::vector<Add> in(500'000);
    for (std::size_t i = 0; i < in.size(); ++i)
        in[i] = {i + 1, rng(), static_cast<std::uint32_t>(rng() % 2'000'000), static_cast<std::uint32_t>(rng() % 1'000)};
    const auto want = fingerprint(in);
    const auto start = std::chrono::steady_clock::now();
    int same = 0;
    for (unsigned seed = 0; seed < 20; ++seed) same += through_queue(in, seed) == want;
    const std::chrono::duration<double> took = std::chrono::steady_clock::now() - start;
    std::printf("20 runs of 500,000 messages through the queue: %d identical, %.0f ns a message\n", same, took.count() / 20 / 500'000 * 1e9);
    assert(same == 20);
    std::puts("S09 threads PASS");
}
