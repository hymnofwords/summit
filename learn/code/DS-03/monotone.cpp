// DS-03.05: a stack whose items are kept in order, so that items which can never matter again are thrown away at once.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region next-greater]
// For every position, the position of the next strictly greater value to its right (n if there is none).
// The stack holds the positions still waiting for a greater value, and their values never increase from bottom to top.
struct NextResult { vector<int> next; long long pops = 0; };
NextResult nextGreater(const vector<ll>& a) {
    int n = a.size();
    NextResult r;
    r.next.assign(n, n);
    vector<int> waiting;
    for (int i = 0; i < n; ++i) {
        while (!waiting.empty() && a[waiting.back()] < a[i]) {   // a[i] is the greater value they were waiting for
            r.next[waiting.back()] = i;
            waiting.pop_back();
            ++r.pops;
        }
        waiting.push_back(i);
    }
    return r;
}
// [endregion]

// [region price-spans]
// Span of day i: how many days in a row, ending at day i, have a price at most today's (day i counts itself).
// Keep a stack of days that are still "taller" than everything after them; the nearest earlier strictly greater day ends the span.
vector<int> spans(const vector<ll>& price) {
    int n = price.size();
    vector<int> span(n);
    vector<int> tall;
    for (int i = 0; i < n; ++i) {
        while (!tall.empty() && price[tall.back()] <= price[i]) tall.pop_back();   // no longer visible from the right
        span[i] = tall.empty() ? i + 1 : i - tall.back();
        tall.push_back(i);
    }
    return span;
}
// [endregion]

// [region largest-rectangle]
// Bars of width 1 and heights h[0..n-1]. The largest rectangle that fits under the bars.
// A bar is popped when a lower bar arrives: that is the first lower bar on its right, and the bar now below it on the stack
// is the first lower bar on its left, so the rectangle with that bar's height is known.
ll largestRectangle(const vector<ll>& h) {
    int n = h.size();
    vector<int> stack;
    ll best = 0;
    for (int i = 0; i <= n; ++i) {
        ll now = (i == n) ? 0 : h[i];                              // a bar of height 0 at the end empties the stack
        while (!stack.empty() && h[stack.back()] >= now) {
            ll height = h[stack.back()];
            stack.pop_back();
            int left = stack.empty() ? 0 : stack.back() + 1;        // first position of the stretch where this bar is lowest
            best = max(best, height * (i - left));
        }
        stack.push_back(i);
    }
    return best;
}
// [endregion]

// [region brute-versions]
// Slow versions that follow the definitions directly, used to check the stack versions.
vector<int> nextGreaterSlow(const vector<ll>& a) {
    int n = a.size();
    vector<int> r(n, n);
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) if (a[j] > a[i]) { r[i] = j; break; }
    return r;
}
vector<int> spansSlow(const vector<ll>& p) {
    int n = p.size();
    vector<int> r(n);
    for (int i = 0; i < n; ++i) {
        int j = i;
        while (j >= 0 && p[j] <= p[i]) --j;
        r[i] = i - j;
    }
    return r;
}
ll largestRectangleSlow(const vector<ll>& h) {
    ll best = 0;
    for (size_t i = 0; i < h.size(); ++i) {
        ll low = h[i];
        for (size_t j = i; j < h.size(); ++j) { low = min(low, h[j]); best = max(best, low * (ll)(j - i + 1)); }
    }
    return best;
}
// [endregion]

static string show(const vector<int>& v) { string s; for (int x : v) s += to_string(x) + " "; return s; }

int main() {
    vector<ll> a = {3, 1, 4, 1, 5, 9, 2, 6};
    auto ng = nextGreater(a);
    cout << "Next strictly greater value to the right (position n = 8 means none):\n\n| position | value | next greater at | its value |\n|---:|---:|---:|---:|\n";
    for (int i = 0; i < 8; ++i)
        cout << "| " << i << " | " << a[i] << " | " << ng.next[i] << " | " << (ng.next[i] < 8 ? to_string(a[ng.next[i]]) : string("-")) << " |\n";
    assert((ng.next == vector<int>{2, 2, 4, 4, 5, 8, 7, 8}));

    vector<ll> price = {100, 80, 60, 70, 60, 75, 85};
    auto sp = spans(price);
    cout << "\nPrice spans for prices 100 80 60 70 60 75 85: " << show(sp) << "\n";
    assert((sp == vector<int>{1, 1, 1, 2, 1, 4, 6}));

    vector<ll> bars = {2, 1, 5, 6, 2, 3};
    cout << "\nLargest rectangle under bars 2 1 5 6 2 3: " << largestRectangle(bars) << " (the bars 5 and 6, width 2, height 5, give 10)\n";
    assert(largestRectangle(bars) == 10);

    mt19937 rng(20270105);
    long long cases = 0, worst = 0, total = 0;
    for (int it = 0; it < 6000; ++it, ++cases) {
        int n = 1 + rng() % 12;
        vector<ll> v(n);
        ll top = 1 + rng() % 8;
        for (auto& x : v) x = 1 + rng() % top;                    // small range, so ties are common
        auto r = nextGreater(v);
        assert(r.next == nextGreaterSlow(v));
        assert(r.pops <= n);                                       // every position is popped at most once
        assert(spans(v) == spansSlow(v));
        assert(largestRectangle(v) == largestRectangleSlow(v));
    }
    for (int n : {1000, 100000}) {                                 // pops stay below n even on awkward inputs
        vector<ll> down(n), up(n), zig(n);
        for (int i = 0; i < n; ++i) { down[i] = n - i; up[i] = i; zig[i] = (i % 2) ? n : i; }
        for (auto* v : {&down, &up, &zig}) { auto r = nextGreater(*v); worst = max(worst, r.pops); total += n; assert(r.pops <= n); }
    }
    cout << "\nThe stack versions matched the slow definitions on " << cases << " random arrays, and the number of pops never passed n (largest seen: " << worst << " pops for 100000 items).\n";
}
