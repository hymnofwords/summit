#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    string s, t;
    cin >> s >> t;
    int best = 0;
    for (int i = 0; i < (int)t.size(); ++i)
        for (int len = 1; i + len <= (int)t.size(); ++len)
            if (s.find(t.substr(i, len)) != string::npos) best = max(best, len);
    cout << best << "\n";
}
