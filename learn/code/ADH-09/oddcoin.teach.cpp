// One coin among n is heavier or lighter. A small search designs every weighing; only the counts matter.
#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// [region solve]
struct Pan { int u, h, l, g; };                              // how many of each kind go on one pan

// u: could be heavy or light. h: can only be heavy. l: can only be light. g: known good.
struct Planner {
    map<array<int, 5>, pair<bool, pair<Pan, Pan>>> memo;
    // Can w weighings always settle this state? If so, `memo` remembers which pans to use first.
    bool solve(int u, int h, int l, int g, int w) {
        if (2 * u + h + l <= 1) return true;                 // at most one explanation left
        int reach = 1;
        for (int i = 0; i < w; ++i) reach *= 3;
        if (2 * u + h + l > reach || w == 0) return false;   // the information bound prunes
        array<int, 5> key{u, h, l, g, w};
        if (memo.count(key)) return memo[key].first;
        memo[key] = {false, {}};
        for (int a = 0; a <= u; ++a)
        for (int b = 0; b <= h; ++b)
        for (int c = 0; c <= l; ++c)
        for (int d = 0; d <= g; ++d) {
            int size = a + b + c + d;                        // left pan: a, b, c, d coins of the four kinds
            if (size == 0) continue;
            for (int e = 0; e <= u - a; ++e)
            for (int f = 0; f <= h - b; ++f)
            for (int i = 0; i <= l - c; ++i) {
                int j = size - e - f - i;                    // good coins fill the right pan
                if (j < 0 || j > g - d) continue;
                int off = u - a - e, offH = h - b - f, offL = l - c - i, all = u + h + l + g;
                // left heavier: left suspects can be heavy, right suspects can be light
                if (!solve(0, a + b, e + i, all - (a + b + e + i), w - 1)) continue;
                if (!solve(0, e + f, a + c, all - (e + f + a + c), w - 1)) continue;
                if (!solve(off, offH, offL, all - off - offH - offL, w - 1)) continue;
                memo[key] = {true, {Pan{a, b, c, d}, Pan{e, f, i, j}}};
                return true;
            }
        }
        return false;
    }
};

void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int w = 1;
    for (long long p = 3; (p - 3) / 2 < n; p *= 3) ++w;
    vector<int> u(n), h, l, g;                               // the real coin numbers of each kind
    iota(u.begin(), u.end(), 1);
    Planner planner;
    while (2 * u.size() + h.size() + l.size() > 1) {         // more than one explanation left
        planner.solve(u.size(), h.size(), l.size(), g.size(), w);
        auto [left, right] = planner.memo[{int(u.size()), int(h.size()), int(l.size()), int(g.size()), w}].second;
        auto take = [](vector<int>& from, int k) {           // remove k coins from a pile
            vector<int> part(from.end() - k, from.end());
            from.resize(from.size() - k);
            return part;
        };
        array<vector<int>, 4> a{take(u, left.u), take(h, left.h), take(l, left.l), take(g, left.g)};
        array<vector<int>, 4> b{take(u, right.u), take(h, right.h), take(l, right.l), take(g, right.g)};
        out << "? " << left.u + left.h + left.l + left.g;
        for (auto* side : {&a, &b})
            for (auto& pile : *side)
                for (int x : pile) out << " " << x;
        out << endl;
        string result;
        in >> result;
        --w;
        auto add = [](vector<int>& to, const vector<int>& from) { to.insert(to.end(), from.begin(), from.end()); };
        if (result == "even") {                              // everything weighed is good
            for (int k = 0; k < 4; ++k) { add(g, a[k]); add(g, b[k]); }
        } else {
            auto& heavy = result == "left" ? a : b;
            auto& light = result == "left" ? b : a;
            add(g, u); add(g, h); add(g, l);                 // everything left off the scale is good
            u.clear(); h.clear(); l.clear();
            add(h, heavy[0]); add(h, heavy[1]); add(g, heavy[2]); add(g, heavy[3]);
            add(l, light[0]); add(l, light[2]); add(g, light[1]); add(g, light[3]);
        }
    }
    if (!h.empty()) out << "! " << h[0] << " H" << endl;
    else out << "! " << l[0] << " L" << endl;
}
// [endregion]

int main() {
    int n, odd;
    char kind;
    cin >> n >> odd >> kind;                                 // hidden: coin 'odd' is heavier 'H' or lighter 'L'
    string reported;
    int asked = 0;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            istringstream q(line.substr(1));
            int m, x;
            q >> m;
            ++asked;
            vector<int> used(n + 1, 0);
            int diff = 0;
            for (int side = 0; side < 2; ++side)
                for (int i = 0; i < m; ++i) {
                    if (!(q >> x) || x < 1 || x > n || used[x]++) return {"-1"};
                    if (x == odd) diff = (side == 0 ? 1 : -1) * (kind == 'H' ? 1 : -1);
                }
            return {diff > 0 ? "left" : diff < 0 ? "right" : "even"};   // which pan is heavier
        }
        reported = line.substr(2);
        return {};
    });
    judge.send(to_string(n));
    solve(judge.in, judge.out);
    int limit = 0;
    for (long long p = 1; (p - 3) / 2 < n; p *= 3) ++limit;  // smallest w with (3^w - 3) / 2 >= n
    if (judge.starved || asked > limit) return 1;
    cout << reported << "\n";
}
