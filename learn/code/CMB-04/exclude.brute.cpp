#include <bits/stdc++.h>
using namespace std;
int main() {
    long long n, count = 0;
    int k;
    cin >> n >> k;
    vector<long long> d(k);
    for (auto& x : d) cin >> x;
    for (long long v = 1; v <= n; ++v) {
        bool any = false;
        for (long long x : d) any |= v % x == 0;
        count += !any;
    }
    cout << count << "\n";
}
