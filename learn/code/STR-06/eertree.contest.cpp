#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// palindromic tree: distinct palindromes and the number of palindromic substrings
pair<int, ll> palindromes(const string& s) {
    struct Node { int len, link, count; map<char, int> next; };
    vector<Node> t{{-1, 0, 0, {}}, {0, 0, 0, {}}};        // roots of length -1 and 0
    vector<int> depth{0, 0};                              // palindromes that are suffixes of a node
    int last = 1;
    ll total = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        auto extend = [&](int v) {                        // longest palindromic suffix that can take s[i]
            while (i - t[v].len - 1 < 0 || s[i - t[v].len - 1] != s[i]) v = t[v].link;
            return v;
        };
        int v = extend(last);
        if (!t[v].next.count(s[i])) {
            int node = t.size(), link = 1;
            if (t[v].len != -1) link = t[extend(t[v].link)].next[s[i]];
            t.push_back({t[v].len + 2, link, 0, {}});
            depth.push_back(depth[link] + 1);
            t[v].next[s[i]] = node;
        }
        last = t[v].next[s[i]];
        total += depth[last];                             // palindromes ending at i
    }
    return {(int)t.size() - 2, total};
}
// [endregion]
int main() {
    string s;
    cin >> s;
    auto [d, total] = palindromes(s);
    cout << d << " " << total << "\n";
}
