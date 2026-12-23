#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s;
    cin >> s;
    set<string> all;
    for (int i = 0; i < (int)s.size(); ++i)
        for (int len = 1; i + len <= (int)s.size(); ++len) all.insert(s.substr(i, len));
    cout << all.size() << "\n";
}
