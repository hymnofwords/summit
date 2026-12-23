#include <bits/stdc++.h>
using namespace std;
using Clock = chrono::steady_clock;

int main() {
    const int n = 10000;
    set<int> s;
    for (int i = 0; i < n; ++i) s.insert(i * 2);
    long long sink = 0;
    auto t = Clock::now();
    for (int q = 0; q < n; ++q) sink += *s.lower_bound(q * 2 + 1);                // the set's own member
    double fast = chrono::duration<double>(Clock::now() - t).count();
    t = Clock::now();
    for (int q = 0; q < n - 1; ++q) sink += *lower_bound(s.begin(), s.end(), q * 2 + 1);   // the general function
    double slow = chrono::duration<double>(Clock::now() - t).count();
    printf("%d queries on %d numbers\n", n, n);
    printf("s.lower_bound(x):                 %.4f seconds\n", fast);
    printf("lower_bound(s.begin(), s.end(), x): %.4f seconds\n", slow);
    printf("the second is about %.0f times slower\n", slow / fast);
    if (sink == 42) puts("");
}
