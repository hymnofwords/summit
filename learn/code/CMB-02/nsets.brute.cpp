#include <bits/stdc++.h>
using namespace std;
int main() {
    long long N, s = 0; int k;
    cin >> N >> k;
    vector<long long> d(k);
    for (auto& x : d) cin >> x;
    for (long long i = 1; i <= N; ++i) {
        bool hit = false;
        for (auto x : d) hit = hit || i % x == 0;
        s += !hit;
    }
    cout << s << "\n";
}
