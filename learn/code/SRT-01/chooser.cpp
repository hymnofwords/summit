// SRT-01.07: which sort for which job. Count the work instead of timing it.
#include <bits/stdc++.h>
using namespace std;

// [region stable-vs-unstable]
// Sort tickets by priority only. A stable sort keeps tickets of equal priority in arrival order.
struct Ticket { int priority; int arrival; };

vector<Ticket> sortedByPriority(vector<Ticket> tickets, bool stable) {
    auto byPriority = [](const Ticket& a, const Ticket& b) { return a.priority < b.priority; };
    if (stable) stable_sort(tickets.begin(), tickets.end(), byPriority);
    else sort(tickets.begin(), tickets.end(), byPriority);
    return tickets;
}
// [endregion]

// [region small-range-and-selection]
// Small whole numbers: counting beats comparing. The middle value alone: nth_element does not sort the rest.
vector<int> sortSmall(const vector<int>& a, int maxValue) {
    vector<int> count(maxValue + 1, 0), out;
    for (int x : a) ++count[x];
    for (int v = 0; v <= maxValue; ++v) out.insert(out.end(), count[v], v);
    return out;
}

int medianOf(vector<int> a) {
    auto middle = a.begin() + a.size() / 2;
    nth_element(a.begin(), middle, a.end());          // puts the right value in place, partly orders the rest
    return *middle;
}
// [endregion]

struct Counter {
    long long* count;
    bool operator()(int a, int b) const { ++*count; return a < b; }
};

int main() {
    mt19937 rng(31);
    vector<Ticket> tickets;
    for (int i = 0; i < 40; ++i) tickets.push_back({(int)(rng() % 3), i});
    auto st = sortedByPriority(tickets, true), un = sortedByPriority(tickets, false);
    bool stableOk = true, unstableOk = true;
    for (size_t i = 1; i < st.size(); ++i) {
        if (st[i - 1].priority == st[i].priority && st[i - 1].arrival > st[i].arrival) stableOk = false;
        if (un[i - 1].priority == un[i].priority && un[i - 1].arrival > un[i].arrival) unstableOk = false;
    }
    assert(stableOk);
    cout << "40 tickets, 3 priorities: stable_sort keeps arrival order inside each priority: " << (stableOk ? "yes" : "no")
         << "; sort keeps it: " << (unstableOk ? "yes" : "no") << "\n\n";

    int n = 200000;
    vector<int> small(n), wide(n);
    for (int i = 0; i < n; ++i) { small[i] = rng() % 100; wide[i] = rng() % 1000000000; }
    cout << "| job (n = 200000) | tool | comparisons made | other work |\n|---|---|---:|---|\n";
    {
        long long c = 0; vector<int> v = wide; sort(v.begin(), v.end(), Counter{&c});
        cout << "| any values | sort | " << c << " | |\n";
        c = 0; v = wide; stable_sort(v.begin(), v.end(), Counter{&c});
        cout << "| any values, stable | stable_sort | " << c << " | extra memory |\n";
    }
    {
        vector<int> out = sortSmall(small, 99);
        assert(is_sorted(out.begin(), out.end()));
        cout << "| values 0..99 | counting | 0 | " << n + 100 << " steps |\n";
        long long c = 0; vector<int> v = small; sort(v.begin(), v.end(), Counter{&c});
        cout << "| values 0..99 | sort | " << c << " | |\n";
    }
    {
        long long c = 0; vector<int> v = wide;
        auto middle = v.begin() + v.size() / 2;
        nth_element(v.begin(), middle, v.end(), Counter{&c});
        vector<int> w = wide; sort(w.begin(), w.end());
        assert(*middle == w[n / 2] && medianOf(wide) == w[n / 2]);
        cout << "| the middle value only | nth_element | " << c << " | |\n";
        c = 0; v = wide;
        partial_sort(v.begin(), v.begin() + 10, v.end(), Counter{&c});
        assert(equal(v.begin(), v.begin() + 10, w.begin()));
        cout << "| the 10 smallest, in order | partial_sort | " << c << " | |\n";
    }
    cout << "\nreference: n log2 n = " << llround(n * log2((double)n)) << ", n = " << n << "\n";
}
