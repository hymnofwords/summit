#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, k;
    cin >> n >> k;
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    ll count = 0;
    do {
        int d = 0;
        for (int i = 0; i + 1 < n; ++i) d += p[i] > p[i + 1];
        count += d == k;
    } while (next_permutation(p.begin(), p.end()));
    cout << count << "\n";
}
