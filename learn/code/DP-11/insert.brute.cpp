#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    int n;
    string s;
    cin >> n;
    if (n > 1) cin >> s;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    ll total = 0;
    do {
        bool ok = true;
        for (int i = 0; i + 1 < n; ++i) ok &= (p[i] < p[i + 1]) == (s[i] == 'I');
        total += ok;
    } while (next_permutation(p.begin(), p.end()));
    cout << total << "\n";
}
