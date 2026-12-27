// S10, going further: replay a recorded day, find one bottleneck, change it, prove the fills are the same.
//   g++ -std=c++20 -O2 -Wall -Wextra further.cpp -o further && ./further
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <chrono>
#include <cstdio>
#include <map>
#include <random>
#include <string>

#include "book.hpp"

using Clock = std::chrono::steady_clock;

struct Msg { std::uint64_t seq; bool add; std::uint32_t id; Side side; std::int32_t price, qty; };

std::vector<Msg> record(std::uint32_t n) {
    std::mt19937_64 rng(7);
    std::vector<Msg> out;
    std::int32_t mid = 1000;
    std::uint32_t id = 0;
    while (out.size() < n) {
        const std::uint64_t seq = out.size() + 1;
        if (id > 0 && rng() % 100 < 45) { out.push_back({seq, false, id - 1 - static_cast<std::uint32_t>(rng() % std::min(id, 2000u)), Side::Buy, 0, 0}); continue; }
        if (rng() % 50 == 0) mid = std::clamp(mid + static_cast<std::int32_t>(rng() % 3) - 1, 200, 1800);
        const Side s = rng() % 2 ? Side::Buy : Side::Sell;
        const auto away = static_cast<std::int32_t>(rng() % 12) - 2;
        out.push_back({seq, true, id++, s, s == Side::Buy ? mid - away : mid + away, static_cast<std::int32_t>(1 + rng() % 9)});
    }
    return out;
}

// [region logs]
struct TextLog {                                          // before: a finished line of text per fill
    std::string text;
    explicit TextLog(std::size_t) {}
    void write(const Fill& f) {
        char line[96];
        const int n = std::snprintf(line, sizeof line, "%u %u %d %d %.4f\n", f.taker, f.maker, f.price, f.qty, f.price * 0.01 * f.qty);
        text.append(line, static_cast<std::size_t>(n));
    }
    std::string finish() const { return text; }
};

struct RawLog {                                           // after: only the 16 bytes; the text is written later
    std::vector<Fill> raw;
    explicit RawLog(std::size_t n) { raw.reserve(n); }
    void write(const Fill& f) { raw.push_back(f); }
    std::string finish() const {
        TextLog t(0);
        for (const Fill& f : raw) t.write(f);
        return t.text;
    }
};
// [endregion]

template <class Log>
struct Engine {
    FastBook book;
    Log log;
    std::vector<Fill> fills;
    explicit Engine(std::size_t n) : book(1, 2000, static_cast<std::uint32_t>(n)), log(n) { fills.reserve(64); }
    void on(const Msg& m) {
        fills.clear();
        if (m.add) book.add(m.id, m.side, m.price, m.qty, fills); else book.cancel(m.id);
        for (const Fill& f : fills) log.write(f);
    }
};

constexpr std::size_t block = 50;                         // the clock is too coarse for a single message

struct Result { std::vector<double> ns; std::string log; };

template <class Log>
Result replay(const std::vector<Msg>& msgs) {             // per block the smallest of 7 runs
    Result r;
    r.ns.assign(msgs.size() / block, 1e18);
    for (int run = 0; run < 7; ++run) {
        Engine<Log> e(msgs.size());
        for (std::size_t b = 0; b < r.ns.size(); ++b) {
            const auto t0 = Clock::now();
            for (std::size_t i = b * block; i < (b + 1) * block; ++i) e.on(msgs[i]);
            r.ns[b] = std::min(r.ns[b], std::chrono::duration<double, std::nano>(Clock::now() - t0).count() / block);
        }
        r.log = e.log.finish();
    }
    return r;
}

double quantile(std::vector<double> v, double q) {
    std::sort(v.begin(), v.end());
    return v[static_cast<std::size_t>(q * static_cast<double>(v.size() - 1))];
}

// Everything arrives at once: how long does message i wait until it is finished?
double burst_p99(const std::vector<double>& ns, std::size_t blocks, double spacing) {
    std::vector<double> late;
    double free = 0;
    for (std::size_t b = 0; b < blocks; ++b) {
        const double arrive = static_cast<double>(b * block) * spacing;
        free = std::max(free, arrive) + ns[b] * block;
        late.push_back(free - arrive);
    }
    return quantile(late, 0.99) / 1000;
}

// [region sequencer]
class Sequencer {                                         // passes messages on only in order
    std::uint64_t next_ = 1;
    std::map<std::uint64_t, Msg> waiting_;
public:
    std::size_t most_waiting = 0;
    template <class F>
    void on(const Msg& m, F&& use) {
        if (m.seq < next_) return;                        // second copy
        if (m.seq > next_) { waiting_.emplace(m.seq, m); most_waiting = std::max(most_waiting, waiting_.size()); return; }
        use(m);
        ++next_;
        for (auto it = waiting_.begin(); it != waiting_.end() && it->first == next_; it = waiting_.erase(it), ++next_) use(it->second);
    }
    bool complete() const { return waiting_.empty(); }
};
// [endregion]

int main() {
    const std::vector<Msg> msgs = record(400'000);

    // Stage times: with an empty log, then with each version
    struct NoLog { explicit NoLog(std::size_t) {} void write(const Fill&) {} std::string finish() const { return {}; } };
    const Result none = replay<NoLog>(msgs), text = replay<TextLog>(msgs), raw = replay<RawLog>(msgs);
    assert(text.log == raw.log && !raw.log.empty());
    std::printf("400,000 messages, %zu fills, both logs byte for byte the same\n", static_cast<std::size_t>(std::count(raw.log.begin(), raw.log.end(), '\n')));
    std::printf("ns per message (blocks of 50)   p50    p99    burst of 20,000, one every 60 ns: p99 delay\n");
    const struct { const char* name; const Result& r; } rows[] = {{"book alone, nothing logged", none}, {"before: text per fill", text}, {"after: raw 16 bytes", raw}};
    for (const auto& x : rows)
        std::printf("%-28s %6.0f %6.0f %18.1f us\n", x.name, quantile(x.r.ns, .5), quantile(x.r.ns, .99), burst_p99(x.r.ns, 400, 60));

    double mean = 0;
    for (std::size_t b = 0; b < 400; ++b) mean += text.ns[b] / 400;
    std::printf("average in the burst with text: %.0f ns per message, so %.0f ns too slow for each one\n", mean, mean - 60);

    // One message of the burst gets lost and arrives again 300 messages later; ten arrive twice
    std::vector<Msg> wire = msgs;
    const Msg lost = wire[5'000];
    wire.erase(wire.begin() + 5'000);
    wire.insert(wire.begin() + 5'300, lost);
    for (std::size_t k = 0; k < 10; ++k) wire.insert(wire.begin() + static_cast<long>(20'000 + 700 * k), wire[19'000 + 500 * k]);
    Engine<RawLog> careless(msgs.size()), careful(msgs.size());
    Sequencer seq;
    for (const Msg& m : wire) seq.on(m, [&](const Msg& x) { careful.on(x); });
    std::vector<Msg> dropped = msgs;                      // what a program sees that ignores the numbers
    dropped.erase(dropped.begin() + 5'000);
    for (const Msg& m : dropped) careless.on(m);
    assert(seq.complete() && careful.log.finish() == raw.log);
    std::size_t same = 0;
    const auto &a = careless.log.raw, &b = careful.log.raw;
    while (same < std::min(a.size(), b.size()) && a[same] == b[same]) ++same;
    std::printf("\nburst with message %llu missing for 300 messages\n", static_cast<unsigned long long>(lost.seq));
    std::printf("  with sequence check: up to %zu messages waited, fills identical to the recording\n", seq.most_waiting);
    std::printf("  without: first wrong fill is number %zu of %zu; %zu fills in total\n", same + 1, b.size(), a.size());
    std::puts("PASS");
}
