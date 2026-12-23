#include <bits/stdc++.h>
using namespace std;
int main() {
    int k, m, n;
    cin >> k >> m >> n;
    set<string> banned;
    while (m--) { string s; cin >> s; banned.insert(s); }
    long long total = 0;
    string word;
    function<void()> go = [&]() {
        if ((int)word.size() == n) { total++; return; }
        for (int c = 0; c < k; ++c) {
            if (!word.empty() && banned.count(string{word.back(), char('a' + c)})) continue;
            word.push_back(char('a' + c));
            go();
            word.pop_back();
        }
    };
    go();
    cout << total % 1000000007 << "\n";
}
