#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, t;
    cin >> n >> t;
    vector<long long> a(n);
    for (auto& x : a) cin >> x;
    vector<int> out(n);
    for (int i = 0; i < n; ++i) {
        int place = 0;
        for (int j = 0; j < n; ++j) { long long p = llabs(a[j] - t), q = llabs(a[i] - t); place += p < q || (p == q && j < i); }
        out[place] = i;
    }
    for (int i : out) cout << i << " ";
    cout << "\n";
}
