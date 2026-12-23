#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n, limit;
    cin >> n >> limit;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    ll c = 0;
    do {
        int s = 0;
        for (int i = 1; i < n; ++i) s += abs(p[i] - p[i - 1]);
        c += s <= limit;
    } while (next_permutation(p.begin(), p.end()));
    cout << c << "\n";
}
