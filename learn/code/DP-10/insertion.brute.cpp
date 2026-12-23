#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    vector<int> p(s.size() + 1);
    iota(p.begin(), p.end(), 1);
    ll c = 0;
    do {
        bool ok = true;
        for (size_t i = 0; i < s.size(); ++i) ok &= (p[i] < p[i + 1]) == (s[i] == '<');
        c += ok;
    } while (next_permutation(p.begin(), p.end()));
    cout << c << "\n";
}
