// S10: one interface, two order books. book.cpp compares them message by message.
#pragma once
#include <cstdint>
#include <functional>
#include <list>
#include <map>
#include <unordered_map>
#include <vector>

// [region interface]
enum class Side : std::uint8_t { Buy, Sell };

struct Fill {
    std::uint32_t taker, maker;
    std::int32_t price, qty;
    bool operator==(const Fill&) const = default;
};

struct Top {                         // best price and total size there; size 0 = empty side
    std::int32_t price = 0;
    std::int64_t qty = 0;
    bool operator==(const Top&) const = default;
};
// [endregion]

// [region simple]
class SimpleBook {
    struct Order { std::uint32_t id; std::int32_t qty; };
    using Level = std::list<Order>;                                  // oldest in front
    std::map<std::int32_t, Level, std::greater<>> bids_;             // highest first
    std::map<std::int32_t, Level> asks_;                             // lowest first
    struct Place { Side side; std::int32_t price; Level::iterator at; };
    std::unordered_map<std::uint32_t, Place> where_;

    template <class Levels, class Crosses>
    void match(Levels& other, std::uint32_t id, std::int32_t& qty, Crosses crosses, std::vector<Fill>& out) {
        while (qty > 0 && !other.empty() && crosses(other.begin()->first)) {
            auto best = other.begin();
            Order& maker = best->second.front();
            const std::int32_t n = std::min(qty, maker.qty);
            out.push_back({id, maker.id, best->first, n});           // the waiting order's price
            qty -= n;
            maker.qty -= n;
            if (maker.qty == 0) {
                where_.erase(maker.id);
                best->second.pop_front();
                if (best->second.empty()) other.erase(best);
            }
        }
    }

public:
    void add(std::uint32_t id, Side side, std::int32_t price, std::int32_t qty, std::vector<Fill>& out) {
        if (side == Side::Buy) match(asks_, id, qty, [&](std::int32_t p) { return p <= price; }, out);
        else match(bids_, id, qty, [&](std::int32_t p) { return p >= price; }, out);
        if (qty == 0) return;
        Level& level = side == Side::Buy ? bids_[price] : asks_[price];
        level.push_back({id, qty});
        where_[id] = {side, price, std::prev(level.end())};
    }
    bool cancel(std::uint32_t id) {
        const auto it = where_.find(id);
        if (it == where_.end()) return false;                        // already filled: normal, not an error
        const Place p = it->second;
        auto drop = [&](auto& levels) {
            auto level = levels.find(p.price);
            level->second.erase(p.at);
            if (level->second.empty()) levels.erase(level);
        };
        if (p.side == Side::Buy) drop(bids_); else drop(asks_);
        where_.erase(it);
        return true;
    }
    Top best(Side side) const {
        auto sum = [](const auto& levels) {
            if (levels.empty()) return Top{};
            Top t{levels.begin()->first, 0};
            for (const Order& o : levels.begin()->second) t.qty += o.qty;
            return t;
        };
        return side == Side::Buy ? sum(bids_) : sum(asks_);
    }
};
// [endregion]

// [region fast]
class FastBook {
    static constexpr std::uint32_t none = 0xFFFFFFFF;
    struct Order {                      // 20 bytes, all in one array, linked by index
        std::int32_t qty = 0;           // 0 = not in the book
        std::int32_t price = 0;
        std::uint32_t prev = none, next = none;
        Side side = Side::Buy;
    };
    struct Level { std::uint32_t head = none, tail = none; std::int64_t qty = 0; };

    std::int32_t low_, high_;           // allowed prices, in ticks
    std::vector<Order> orders_;         // position = order id
    std::vector<Level> bids_, asks_;    // position = price - low_
    std::int32_t bid_, ask_;            // best prices; low_ - 1 and high_ + 1 = empty

    Level& level(Side s, std::int32_t p) { return (s == Side::Buy ? bids_ : asks_)[static_cast<std::size_t>(p - low_)]; }

    void unlink(std::uint32_t id) {
        Order& o = orders_[id];
        Level& l = level(o.side, o.price);
        (o.prev == none ? l.head : orders_[o.prev].next) = o.next;
        (o.next == none ? l.tail : orders_[o.next].prev) = o.prev;
        l.qty -= o.qty;
        o.qty = 0;
        if (o.side == Side::Buy) while (bid_ >= low_ && level(Side::Buy, bid_).head == none) --bid_;
        else while (ask_ <= high_ && level(Side::Sell, ask_).head == none) ++ask_;
    }

public:
    FastBook(std::int32_t low, std::int32_t high, std::uint32_t max_orders)
        : low_(low), high_(high), orders_(max_orders), bids_(static_cast<std::size_t>(high - low + 1)),
          asks_(static_cast<std::size_t>(high - low + 1)), bid_(low - 1), ask_(high + 1) {}

    void add(std::uint32_t id, Side side, std::int32_t price, std::int32_t qty, std::vector<Fill>& out) {
        const Side other = side == Side::Buy ? Side::Sell : Side::Buy;
        while (qty > 0 && (side == Side::Buy ? ask_ <= price && ask_ <= high_ : bid_ >= price && bid_ >= low_)) {
            const std::int32_t at = side == Side::Buy ? ask_ : bid_;
            Level& l = level(other, at);
            const std::uint32_t maker = l.head;
            Order& m = orders_[maker];
            const std::int32_t n = std::min(qty, m.qty);
            out.push_back({id, maker, at, n});
            qty -= n;
            if (n == m.qty) unlink(maker);
            else { m.qty -= n; l.qty -= n; }
        }
        if (qty == 0) return;
        Level& l = level(side, price);
        orders_[id] = {qty, price, l.tail, none, side};
        (l.tail == none ? l.head : orders_[l.tail].next) = id;
        l.tail = id;
        l.qty += qty;
        if (side == Side::Buy) bid_ = std::max(bid_, price); else ask_ = std::min(ask_, price);
    }
    bool cancel(std::uint32_t id) {
        if (id >= orders_.size() || orders_[id].qty == 0) return false;
        unlink(id);
        return true;
    }
    Top best(Side side) const {
        if (side == Side::Buy) return bid_ < low_ ? Top{} : Top{bid_, bids_[static_cast<std::size_t>(bid_ - low_)].qty};
        return ask_ > high_ ? Top{} : Top{ask_, asks_[static_cast<std::size_t>(ask_ - low_)].qty};
    }
};
// [endregion]
