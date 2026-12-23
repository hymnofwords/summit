#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Eertree {                                                 // one node per distinct palindrome
    struct Node {
        array<int, 26> next;
        int len, link;
        ll count;                                               // how often it was the longest suffix palindrome
    };
    vector<Node> t;
    string s;
    int last = 1;
    Eertree() {
        t.push_back({{}, -1, 0, 0});                            // the imaginary root of length -1
        t.push_back({{}, 0, 0, 0});                             // the empty palindrome
    }
    int reach(int v) const {                                    // longest v that can be wrapped by the new letter
        int i = s.size() - 1;
        while (i - t[v].len - 1 < 0 || s[i - t[v].len - 1] != s[i]) v = t[v].link;
        return v;
    }
    void extend(char ch) {
        s += ch;
        int c = ch - 'a', p = reach(last);
        if (!t[p].next[c]) {
            int u = t.size();
            t.push_back({{}, t[p].len + 2, 1, 0});              // link 1 = empty, for single letters
            if (p != 0) t[u].link = t[reach(t[p].link)].next[c];
            t[p].next[c] = u;
        }
        last = t[p].next[c];
        ++t[last].count;
    }
};
// {number of different palindromes, number of palindromic substrings counted with repeats}
pair<ll, ll> palindromes(const string& s) {
    Eertree e;
    for (char c : s) e.extend(c);
    ll total = 0;
    for (int v = (int)e.t.size() - 1; v > 1; --v) {             // children were created after their links
        e.t[e.t[v].link].count += e.t[v].count;
        total += e.t[v].count;
    }
    return {(ll)e.t.size() - 2, total};
}
// [endregion]
int main() {
    string s;
    cin >> s;
    auto [d, total] = palindromes(s);
    cout << d << " " << total << "\n";
}
