// abovemean: n numbers. Print their sum, then how many of them are strictly above the mean.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
struct Report {
    long long sum;
    long long above;
};

Report summarise(const vector<int>& a) {
    auto total = 0LL;                              // long long: a plain 0 would make total an int
    for (auto x : a) total += x;                   // x is an int copy; the sum is added in 64 bits
    auto n = static_cast<long long>(a.size());     // size() is unsigned: convert before any arithmetic
    auto above = 0LL;
    for (const auto& x : a)
        if (x * n > total) ++above;                // x > total / n, with no division and no rounding
    return {total, above};
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n);
    for (int& x : a) scanf("%d", &x);
    auto r = summarise(a);
    printf("%lld\n%lld\n", r.sum, r.above);
}
