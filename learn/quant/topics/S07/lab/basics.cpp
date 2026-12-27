// S07: everything shown in the lessons, with tests. Build and run:
//   g++ -std=c++20 -O2 -Wall -Wextra -Wconversion basics.cpp -o basics && ./basics
#undef NDEBUG
#include <algorithm>
#include <cassert>
#include <charconv>
#include <cstdint>
#include <iostream>
#include <limits>
#include <memory>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

// [region ticks]
using Ticks = std::int64_t;  // price in hundredths of a cent: 101.25 is 1'012'500

constexpr Ticks notional(Ticks price, std::int32_t qty) {
    return price * qty;  // the 32-bit qty is widened to 64 bits first
}
// [endregion]

// [region byvalue]
void add_wrong(std::vector<int> v) { v.push_back(4); }          // works on a copy
void add_right(std::vector<int>& v) { v.push_back(4); }         // works on yours
long long total(const std::vector<int>& v) {                    // reads, no copy
    long long sum = 0;
    for (int x : v) sum += x;
    return sum;
}
// [endregion]

// [region find]
struct Order {
    int id;
    int qty;
};

const Order* find(const std::vector<Order>& orders, int id) {
    for (const Order& o : orders)
        if (o.id == id) return &o;
    return nullptr;  // "not there" is a possible answer
}
// [endregion]

// [region raii]
struct Session {
    std::string& log;
    explicit Session(std::string& l) : log(l) { log += "open;"; }
    ~Session() { log += "close;"; }                 // runs on every way out
    Session(const Session&) = delete;               // two owners would close twice
    Session& operator=(const Session&) = delete;
};

void trade(std::string& log, bool fail) {
    Session s(log);
    log += "trade;";
    if (fail) throw std::runtime_error("rejected");
    log += "ok;";
}   // ~Session() runs here, with or without the exception
// [endregion]

// [region owner]
struct Strategy {
    virtual ~Strategy() = default;
    virtual int target(Ticks price) const = 0;
};
struct Threshold final : Strategy {
    Ticks limit;
    explicit Threshold(Ticks l) : limit(l) {}
    int target(Ticks price) const override { return price < limit ? 100 : 0; }
};

std::unique_ptr<Strategy> make_strategy(Ticks limit) {
    return std::make_unique<Threshold>(limit);  // no delete anywhere
}
// [endregion]

// [region position]
enum class Side { Buy, Sell };

class Position {
public:
    void fill(Side side, int qty, Ticks price) {
        if (qty <= 0) throw std::invalid_argument("qty must be positive");
        const int signed_qty = side == Side::Buy ? qty : -qty;
        qty_ += signed_qty;
        cash_ -= notional(price, signed_qty);
    }
    int qty() const { return qty_; }
    Ticks value(Ticks price) const { return cash_ + notional(price, qty_); }

private:
    int qty_ = 0;       // nobody outside can change one
    Ticks cash_ = 0;    // without the other
};
// [endregion]

// [region parse]
std::optional<Ticks> parse_price(std::string_view s) {
    const auto dot = s.find('.');
    const std::string_view whole = s.substr(0, dot);
    std::string_view frac = dot == std::string_view::npos ? std::string_view{} : s.substr(dot + 1);
    if (whole.empty() || frac.size() > 4) return std::nullopt;

    auto digits = [](std::string_view t) -> std::optional<Ticks> {
        Ticks v = 0;
        const auto [end, err] = std::from_chars(t.data(), t.data() + t.size(), v);
        if (err != std::errc{} || end != t.data() + t.size() || v < 0) return std::nullopt;
        return v;
    };
    const auto w = digits(whole);
    if (!w || *w > 1'000'000'000) return std::nullopt;
    Ticks f = 0;
    if (!frac.empty()) {
        const auto parsed = digits(frac);
        if (!parsed) return std::nullopt;
        f = *parsed;
        for (auto n = frac.size(); n < 4; ++n) f *= 10;
    }
    return *w * 10'000 + f;
}
// [endregion]

// [region report]
struct Row {
    std::string name;
    Position pos;
};

std::vector<Row> read_trades(std::istream& in, int& rejected) {
    std::unordered_map<std::string, Position> book;
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream cells(line);
        std::string name, side, qty, price;
        const bool four = std::getline(cells, name, ',') && std::getline(cells, side, ',') &&
                          std::getline(cells, qty, ',') && std::getline(cells, price);
        int q = 0;
        const auto [end, err] = std::from_chars(qty.data(), qty.data() + qty.size(), q);
        const auto px = parse_price(price);
        if (!four || err != std::errc{} || end != qty.data() + qty.size() || q <= 0 || !px || (side != "B" && side != "S")) {
            ++rejected;  // counted, never dropped in silence
            continue;
        }
        book[name].fill(side == "B" ? Side::Buy : Side::Sell, q, *px);
    }
    std::vector<Row> rows;
    for (const auto& [name, pos] : book) rows.push_back({name, pos});
    std::sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.name < b.name; });
    return rows;
}
// [endregion]

int main() {
    // Lesson 1
    std::cout << "int holds up to " << std::numeric_limits<int>::max() << '\n';
    std::cout << "7 / 2 = " << 7 / 2 << ", -7 / 2 = " << -7 / 2 << ", -7 % 2 = " << -7 % 2 << '\n';
    std::cout << "notional of 30,000 at 101.25 in ticks: " << notional(1'012'500, 30'000) << '\n';
    const std::vector<int> empty;
    std::cout << "empty.size() - 1 = " << empty.size() - 1 << '\n';
    assert(notional(1'012'500, 30'000) == 30'375'000'000);

    // Lesson 2
    std::vector<int> v{1, 2, 3};
    add_wrong(v);
    assert(total(v) == 6);
    add_right(v);
    assert(total(v) == 10);
    const std::vector<Order> orders{{7, 100}, {9, 40}};
    assert(find(orders, 9)->qty == 40);
    assert(find(orders, 8) == nullptr);

    // Lesson 3
    std::string log;
    trade(log, false);
    try {
        trade(log, true);
    } catch (const std::runtime_error&) {
        log += "caught;";
    }
    std::cout << log << '\n';
    assert(log == "open;trade;ok;close;open;trade;close;caught;");
    const auto s = make_strategy(1'000'000);
    assert(s->target(999'999) == 100 && s->target(1'000'000) == 0);
    auto moved = make_strategy(5);
    const auto owner = std::move(moved);
    assert(moved == nullptr && owner != nullptr);

    // Lesson 4
    Position p;
    p.fill(Side::Buy, 100, 500'000);
    p.fill(Side::Sell, 40, 520'000);
    std::cout << "position " << p.qty() << ", value at 51.00: " << p.value(510'000) / 10'000 << '\n';
    assert(p.qty() == 60 && p.value(510'000) == 1'400'000);
    bool refused = false;
    try {
        p.fill(Side::Buy, -5, 1);
    } catch (const std::invalid_argument&) {
        refused = true;
    }
    assert(refused && p.qty() == 60);

    // Lesson 5
    assert(parse_price("101.25") == 1'012'500 && parse_price("7") == 70'000 && parse_price("0.0001") == 1);
    for (const char* bad : {"", ".5", "1.23456", "12a", "1.2.3", "-3", "1.-5", " 7"}) assert(!parse_price(bad));
    std::istringstream file("KITE,B,100,50.00\nLARK,B,10,7.5\nKITE,S,40,52\nKITE,S,ten,52\nLARK,X,1,7\n\n");
    int rejected = 0;
    const auto rows = read_trades(file, rejected);
    for (const Row& r : rows) std::cout << r.name << ' ' << r.pos.qty() << '\n';
    std::cout << "rejected " << rejected << '\n';
    assert(rows.size() == 2 && rows[0].name == "KITE" && rows[0].pos.qty() == 60 && rejected == 3);
    std::cout << "S07 basics PASS\n";
}
