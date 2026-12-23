// LNG-14 snippets: every region shown in the article, checked by assertions in main.
#include <algorithm>
#include <cassert>
#include <compare>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

// [region parcel]
struct Parcel {
    int id = 0;
    int weight = 0;            // grams
    string city;
};
// [endregion]

// [region parcel-use]
int totalWeight(const vector<Parcel>& parcels) {
    int total = 0;
    for (const Parcel& p : parcels) total += p.weight;
    return total;
}
// [endregion]

// [region heaviest]
Parcel heaviest(const vector<Parcel>& parcels) {   // the list must not be empty
    Parcel best = parcels[0];
    for (const Parcel& p : parcels)
        if (p.weight > best.weight) best = p;      // copies all members at once
    return best;
}
// [endregion]

// [region member-functions]
struct Rect {
    long long width, height;
    long long area() const { return width * height; }   // const: does not change the rectangle
    void scale(long long k) { width *= k; height *= k; }
};
// [endregion]

// [region constructor]
struct Segment {
    int from, to;
    Segment(int a, int b) : from(min(a, b)), to(max(a, b)) {}   // always from <= to
    int length() const { return to - from; }
};
// [endregion]

// [region pair-basics]
pair<int, int> minMax(const vector<int>& a) {      // the list must not be empty
    pair<int, int> res{a[0], a[0]};
    for (int x : a) {
        res.first = min(res.first, x);
        res.second = max(res.second, x);
    }
    return res;
}
// [endregion]

// [region pair-sort-index]
vector<int> positionsBySize(const vector<int>& a) {
    vector<pair<int, int>> order;
    for (int i = 0; i < (int)a.size(); ++i) order.push_back({a[i], i});
    sort(order.begin(), order.end());              // by value, then by position
    vector<int> pos;
    for (auto [value, i] : order) pos.push_back(i);
    return pos;
}
// [endregion]

// [region pair-key]
int distinctCells(const vector<pair<int, int>>& moves) {
    set<pair<int, int>> visited;                   // a pair works as a key
    int r = 0, c = 0;
    visited.insert({r, c});
    for (auto [dr, dc] : moves) {
        r += dr;
        c += dc;
        visited.insert({r, c});
    }
    return (int)visited.size();
}
// [endregion]

// [region tuple-basics]
tuple<int, int, int> toClock(int seconds) {
    return {seconds / 3600, seconds / 60 % 60, seconds % 60};
}
// [endregion]

// [region tuple-tie]
int secondsOf(const tuple<int, int, int>& clock) {
    int h, m, s;
    tie(h, m, s) = clock;                          // unpack into existing variables
    return h * 3600 + m * 60 + s;
}
// [endregion]

// [region tie-swap]
long long fibonacci(int n) {
    long long a = 0, b = 1;
    for (int i = 0; i < n; ++i) tie(a, b) = make_tuple(b, a + b);
    return a;
}
// [endregion]

// [region tuple-events]
int mostVisitors(const vector<pair<int, int>>& visits) {   // [enter, leave), leave is free again
    vector<tuple<int, int>> events;
    for (auto [enter, leave] : visits) {
        events.push_back({enter, +1});
        events.push_back({leave, -1});             // -1 < +1: leaving comes first at equal times
    }
    sort(events.begin(), events.end());
    int now = 0, best = 0;
    for (auto [time, change] : events) {
        now += change;
        best = max(best, now);
    }
    return best;
}
// [endregion]

// [region less-by-hand]
bool pairLess(const pair<int, int>& p, const pair<int, int>& q) {
    if (p.first != q.first) return p.first < q.first;
    return p.second < q.second;                    // only reached when the firsts are equal
}
// [endregion]

// [region best-earliest]
int earliestMaximum(const vector<int>& a) {        // index of the first largest value
    pair<int, int> best{a[0], 0};
    for (int i = 1; i < (int)a.size(); ++i) best = max(best, {a[i], -i});
    return -best.second;
}
// [endregion]

// [region date]
struct Date {
    int day, month, year;
};
bool before(const Date& a, const Date& b) {
    return tie(a.year, a.month, a.day) < tie(b.year, b.month, b.day);
}
// [endregion]

// [region operator-less]
struct Player {
    string name;
    int solved, penalty;
    bool operator<(const Player& other) const {    // "I come before other"
        if (solved != other.solved) return solved > other.solved;       // more solved first
        if (penalty != other.penalty) return penalty < other.penalty;   // then less penalty
        return name < other.name;                                       // then the alphabet
    }
};
// [endregion]

// [region operator-tie]
struct Runner {
    string name;
    int laps, time;
    bool operator<(const Runner& o) const {
        return tie(o.laps, time, name) < tie(laps, o.time, o.name);     // laps swapped: more first
    }
};
// [endregion]

// [region fraction]
struct Fraction {
    long long num, den;                            // den > 0, checked by the constructor
    Fraction(long long n, long long d) : num(d < 0 ? -n : n), den(d < 0 ? -d : d) {}
    bool operator<(const Fraction& o) const { return num * o.den < o.num * den; }
};
// [endregion]

// [region spaceship-default]
struct Seat {
    int row, number;
    auto operator<=>(const Seat&) const = default;  // all six comparisons, member by member
};
// [endregion]

// [region spaceship-custom]
struct Team {
    int points, goals;
    string name;
    strong_ordering operator<=>(const Team& o) const {
        if (auto c = o.points <=> points; c != 0) return c;   // swapped: more points first
        if (auto c = o.goals <=> goals; c != 0) return c;
        return name <=> o.name;
    }
    bool operator==(const Team&) const = default;
};
// [endregion]

// [region spaceship-ratio]
struct Ratio {
    long long num, den;                            // den > 0
    weak_ordering operator<=>(const Ratio& o) const { return num * o.den <=> o.num * den; }
    bool operator==(const Ratio& o) const { return num * o.den == o.num * den; }
};
// [endregion]

// [region vector-compare]
bool olderVersion(const vector<int>& a, const vector<int>& b) {
    return a < b;                                  // first difference decides, then length
}
// [endregion]

// [region edge-key]
int differentRoads(const vector<pair<int, int>>& roads) {
    set<pair<int, int>> known;
    for (auto [u, v] : roads) known.insert({min(u, v), max(u, v)});   // 5-2 and 2-5 are one road
    return (int)known.size();
}
// [endregion]

// [region merge-lists]
struct Overlap { vector<string> both, onlyA, onlyB; };

Overlap compareLists(const vector<string>& a, const vector<string>& b) {   // both sorted, no repeats
    Overlap res;
    size_t i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        auto c = a[i] <=> b[j];                    // one comparison, three cases
        if (c < 0) res.onlyA.push_back(a[i++]);
        else if (c > 0) res.onlyB.push_back(b[j++]);
        else { res.both.push_back(a[i]); ++i; ++j; }
    }
    while (i < a.size()) res.onlyA.push_back(a[i++]);
    while (j < b.size()) res.onlyB.push_back(b[j++]);
    return res;
}
// [endregion]

int main() {
    assert(differentRoads({{5, 2}, {2, 5}, {2, 3}}) == 2);
    Overlap ov = compareLists({"ada", "ben", "zoe"}, {"ben", "cy"});
    assert((ov.both == vector<string>{"ben"}) && (ov.onlyA == vector<string>{"ada", "zoe"}) && (ov.onlyB == vector<string>{"cy"}));
    assert(compareLists({}, {"x"}).onlyB.size() == 1);
    vector<Parcel> ps{{1, 300, "Leeds"}, {2, 900, "York"}, {3, 900, "Bath"}};
    assert(totalWeight(ps) == 2100);
    assert(heaviest(ps).id == 2);
    Parcel empty;
    assert(empty.id == 0 && empty.city.empty());
    Parcel copy = ps[0];
    copy.weight = 1;
    assert(ps[0].weight == 300);

    Rect r{3, 4};
    r.scale(2);
    assert(r.area() == 48);
    Segment s(9, 4);
    assert(s.from == 4 && s.length() == 5);

    assert((minMax({4, 1, 7}) == pair{1, 7}));
    assert((positionsBySize({30, 10, 20, 10}) == vector<int>{1, 3, 2, 0}));
    assert(distinctCells({{0, 1}, {1, 0}, {0, -1}, {-1, 0}}) == 4);

    assert((toClock(3725) == tuple{1, 2, 5}));
    assert(get<1>(toClock(3725)) == 2);
    assert(secondsOf({1, 2, 5}) == 3725);
    assert(fibonacci(10) == 55 && fibonacci(0) == 0);
    assert(mostVisitors({{1, 5}, {5, 9}, {4, 6}}) == 2);
    assert(mostVisitors({{1, 5}, {5, 9}}) == 1);

    for (int a = 0; a < 3; ++a) for (int b = 0; b < 3; ++b)
        for (int c = 0; c < 3; ++c) for (int d = 0; d < 3; ++d)
            assert(pairLess({a, b}, {c, d}) == (pair{a, b} < pair{c, d}));
    assert(earliestMaximum({3, 9, 2, 9}) == 1);
    assert(before({31, 12, 2025}, {1, 1, 2026}) && !before({1, 1, 2026}, {1, 1, 2026}));
    assert((tuple{2, 1, 3} < tuple{2, 1, 4}) && (tuple{1, 5, 3} < tuple{2, 1, 3}));

    vector<Player> pl{{"Mia", 3, 50}, {"Ben", 4, 90}, {"Ada", 3, 50}, {"Zoe", 3, 40}};
    sort(pl.begin(), pl.end());
    assert(pl[0].name == "Ben" && pl[1].name == "Zoe" && pl[2].name == "Ada" && pl[3].name == "Mia");
    vector<Runner> ru{{"Mia", 3, 50}, {"Ben", 4, 90}, {"Ada", 3, 50}, {"Zoe", 3, 40}};
    sort(ru.begin(), ru.end());
    assert(ru[0].name == "Ben" && ru[1].name == "Zoe" && ru[2].name == "Ada" && ru[3].name == "Mia");
    assert(Fraction(1, 3) < Fraction(1, 2) && Fraction(1, -2) < Fraction(1, 3) && !(Fraction(1, 2) < Fraction(2, 4)));

    assert((Seat{3, 9} < Seat{4, 1}) && (Seat{3, 9} >= Seat{3, 9}) && (Seat{3, 9} != Seat{3, 8}));
    vector<Team> te{{4, 9, "Reds"}, {6, 2, "Blues"}, {4, 9, "Greens"}};
    sort(te.begin(), te.end());
    assert(te[0].name == "Blues" && te[1].name == "Greens" && te[2].name == "Reds");
    assert((5 <=> 7) < 0 && (7 <=> 7) == 0);
    assert((Ratio{1, 2} <=> Ratio{2, 4}) == 0 && (Ratio{1, 3} < Ratio{1, 2}) && (Ratio{1, 2} == Ratio{3, 6}));
    assert(olderVersion({1, 2, 9}, {1, 10}) && olderVersion({1, 2}, {1, 2, 0}) && !olderVersion({2}, {1, 9}));
    cout << "snippets ok\n";
}
