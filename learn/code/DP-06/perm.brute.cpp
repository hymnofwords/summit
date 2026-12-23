#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    string s;
    if (n > 1) cin >> s;
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    long long total = 0;
    do {
        bool ok = true;
        for (int i = 0; i + 1 < n; ++i) ok &= s[i] == '<' ? p[i] < p[i + 1] : p[i] > p[i + 1];
        total += ok;
    } while (next_permutation(p.begin(), p.end()));
    cout << total << "\n";
}
