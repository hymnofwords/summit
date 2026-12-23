#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    long long k;
    cin >> s >> k;
    set<string> all;
    for (int i = 0; i < (int)s.size(); ++i)
        for (int len = 1; i + len <= (int)s.size(); ++len) all.insert(s.substr(i, len));
    if (k > (ll)all.size()) cout << "-\n";
    else cout << *next(all.begin(), k - 1) << "\n";
}
