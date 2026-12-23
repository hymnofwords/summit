#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;

template <class F> double seconds(F f) {
    auto t = Clock::now();
    f();
    return chrono::duration<double>(Clock::now() - t).count();
}

int main() {
    const int n = 1000000;
    mt19937 rng(12345);
    vector<int> a(n), b(n);
    for (int& x : a) x = (int)(rng() % 1000000000);
    for (int& x : b) x = (int)(rng() % 1000000000);
    cout << "n = " << n << " random numbers per list\n\n";
    long long sink = 0;

    cout << "How many numbers of list b also occur in list a?\n";
    cout << "| way | seconds |\n|---|---:|\n";
    printf("| set | %.2f |\n", seconds([&] { set<int> s(a.begin(), a.end()); for (int x : b) sink += s.count(x); }));
    printf("| unordered_set | %.2f |\n", seconds([&] { unordered_set<int> s(a.begin(), a.end()); for (int x : b) sink += s.count(x); }));
    printf("| sort both, then walk | %.2f |\n", seconds([&] {
        vector<int> p = a, q = b;
        sort(p.begin(), p.end()); sort(q.begin(), q.end());
        size_t i = 0, j = 0;
        while (i < p.size() && j < q.size()) { if (p[i] < q[j]) ++i; else if (p[i] > q[j]) ++j; else { ++sink; ++i; ++j; } }
    }));

    cout << "\nHow often does the most frequent value occur? (values in 1 .. 1000000)\n";
    for (int& x : a) x = x % 1000000 + 1;
    cout << "| way | seconds |\n|---|---:|\n";
    printf("| map | %.2f |\n", seconds([&] { map<int, int> m; int best = 0; for (int x : a) best = max(best, ++m[x]); sink += best; }));
    printf("| unordered_map | %.2f |\n", seconds([&] { unordered_map<int, int> m; int best = 0; for (int x : a) best = max(best, ++m[x]); sink += best; }));
    printf("| array | %.2f |\n", seconds([&] { vector<int> c(1000001); int best = 0; for (int x : a) best = max(best, ++c[x]); sink += best; }));

    cout << "\nPush n numbers, then n times: take the smallest out and push a new number.\n";
    cout << "| way | seconds |\n|---|---:|\n";
    printf("| multiset | %.2f |\n", seconds([&] {
        multiset<int> m(a.begin(), a.end());
        for (int x : b) { sink += *m.begin(); m.erase(m.begin()); m.insert(x); }
    }));
    printf("| priority_queue | %.2f |\n", seconds([&] {
        priority_queue<int, vector<int>, greater<>> q(a.begin(), a.end());
        for (int x : b) { sink += q.top(); q.pop(); q.push(x); }
    }));
    if (sink == 42) cout << "\n";
}
