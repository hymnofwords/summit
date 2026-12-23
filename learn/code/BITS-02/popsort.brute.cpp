#include <bits/stdc++.h>
using namespace std;
int bits(long long x) { int c = 0; while (x) { c += x & 1; x >>= 1; } return c; }
int main() {
    int n;
    scanf("%d", &n);
    vector<long long> a(n);
    for (auto& x : a) scanf("%lld", &x);
    for (int i = 1; i < n; ++i)                                         // insertion sort by (bits, value)
        for (int j = i; j > 0; --j) {
            bool less = bits(a[j]) != bits(a[j - 1]) ? bits(a[j]) < bits(a[j - 1]) : a[j] < a[j - 1];
            if (!less) break;
            swap(a[j], a[j - 1]);
        }
    for (int i = 0; i < n; ++i) printf("%lld%c", a[i], i + 1 < n ? ' ' : '\n');
}
