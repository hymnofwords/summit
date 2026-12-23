// DS-03.06: a stack that can say its maximum at any moment, and a queue that can say its minimum, both in O(1) per step.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region max-stack]
// Each item remembers the largest value at or below it. Popping throws the memory away with the item, so the
// answer to "what is the maximum now?" is always the memory on the top item.
struct MaxStack {
    vector<pair<ll, ll>> items;                       // {value, maximum of everything from the bottom up to here}
    bool empty() const { return items.empty(); }
    void push(ll x) { items.push_back({x, items.empty() ? x : max(x, items.back().second)}); }
    ll pop() { ll x = items.back().first; items.pop_back(); return x; }
    ll top() const { return items.back().first; }
    ll biggest() const { return items.back().second; }
};
// [endregion]

// [region min-queue]
// A queue with a minimum, built from two stacks. New items go on the `in` stack. Items leave from the `out` stack;
// when `out` is empty, everything moves over from `in`, which reverses the order so the oldest item ends up on top.
// Every item moves at most once, so the total work is O(1) per item.
struct MinStack {
    vector<pair<ll, ll>> items;                       // {value, minimum from the bottom up to here}
    bool empty() const { return items.empty(); }
    void push(ll x) { items.push_back({x, items.empty() ? x : min(x, items.back().second)}); }
    ll pop() { ll x = items.back().first; items.pop_back(); return x; }
    ll smallest() const { return items.back().second; }
};
struct MinQueue {
    MinStack in, out;
    long long moved = 0;
    bool empty() const { return in.empty() && out.empty(); }
    void push(ll x) { in.push(x); }
    ll pop() {
        if (out.empty()) while (!in.empty()) { out.push(in.pop()); ++moved; }
        return out.pop();
    }
    ll smallest() const {
        if (in.empty()) return out.smallest();
        if (out.empty()) return in.smallest();
        return min(in.smallest(), out.smallest());
    }
};
// [endregion]

int main() {
    cout << "A stack with max (value, max of everything below and including it):\n\n| action | stack bottom to top | max |\n|---|---|---:|\n";
    MaxStack s;
    for (ll x : {3, 1, 4, 1, 5}) {
        s.push(x);
        string text;
        for (auto& it : s.items) text += to_string(it.first) + "/" + to_string(it.second) + " ";
        cout << "| push " << x << " | " << text << "| " << s.biggest() << " |\n";
    }
    for (int i = 0; i < 2; ++i) {
        ll x = s.pop();
        string text;
        for (auto& it : s.items) text += to_string(it.first) + "/" + to_string(it.second) + " ";
        cout << "| pop -> " << x << " | " << text << "| " << s.biggest() << " |\n";
    }
    assert(s.biggest() == 4);

    cout << "\nA queue with min made of two stacks:\n\n| action | queue (oldest first) | min | items moved so far |\n|---|---|---:|---:|\n";
    MinQueue q;
    deque<ll> shadow;
    auto row = [&](const string& what) {
        string text;
        for (ll v : shadow) text += to_string(v) + " ";
        cout << "| " << what << " | " << text << "| " << (q.empty() ? string("-") : to_string(q.smallest())) << " | " << q.moved << " |\n";
    };
    for (ll x : {5, 2, 8}) { q.push(x); shadow.push_back(x); row("push " + to_string(x)); }
    ll got = q.pop(); shadow.pop_front(); row("pop -> " + to_string(got));
    for (ll x : {1, 9}) { q.push(x); shadow.push_back(x); row("push " + to_string(x)); }
    got = q.pop(); shadow.pop_front(); row("pop -> " + to_string(got));
    got = q.pop(); shadow.pop_front(); row("pop -> " + to_string(got));
    assert(q.smallest() == 1);

    mt19937 rng(20270105);
    long long ops = 0, worstMoves = 0;
    for (int round = 0; round < 2000; ++round) {
        MaxStack a;
        vector<ll> plain;
        MinQueue b;
        deque<ll> d;
        int pushes = 0;
        for (int i = 0; i < 60; ++i, ++ops) {
            int c = rng() % 5;
            ll x = rng() % 20;
            if (c < 3) {
                a.push(x); plain.push_back(x);
                b.push(x); d.push_back(x); ++pushes;
            } else {
                if (!plain.empty()) { assert(a.pop() == plain.back()); plain.pop_back(); }
                if (!d.empty()) { assert(b.pop() == d.front()); d.pop_front(); }
            }
            if (!plain.empty()) assert(a.biggest() == *max_element(plain.begin(), plain.end()) && a.top() == plain.back());
            if (!d.empty()) assert(b.smallest() == *min_element(d.begin(), d.end()));
            assert(a.empty() == plain.empty() && b.empty() == d.empty());
        }
        assert(b.moved <= pushes);                       // each pushed item crossed over at most once
        worstMoves = max(worstMoves, b.moved);
    }
    cout << "\nBoth structures matched a scan of the plain contents on " << ops << " random steps, and no item ever crossed from one stack to the other more than once.\n";
}
