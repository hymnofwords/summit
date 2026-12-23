#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
bool lyndonWord(const string& w) {
    for (int i = 1; i < (int)w.size(); ++i)
        if (w.substr(i) <= w) return false;
    return true;
}
int main() {
    string s;
    cin >> s;
    int n = s.size();
    for (int i = 0; i < n;) {
        int best = 1;
        for (int len = 1; i + len <= n; ++len)
            if (lyndonWord(s.substr(i, len))) best = len;
        cout << s.substr(i, best) << " ";
        i += best;
    }
    string low = s;
    for (int i = 0; i < n; ++i) low = min(low, s.substr(i) + s.substr(0, i));
    cout << "\n" << low << "\n";
}
