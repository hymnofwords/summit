#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    set<string> all;
    ll total = 0;
    for (int i = 0; i < (int)s.size(); ++i)
        for (int len = 1; i + len <= (int)s.size(); ++len) {
            string w = s.substr(i, len);
            if (w == string(w.rbegin(), w.rend())) all.insert(w), ++total;
        }
    cout << all.size() << " " << total << "\n";
}
