#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct SuffixAutomaton {                                         // lower-case letters
    struct State {
        array<int, 26> next;
        int link, len;
    };
    vector<State> st;
    int last = 0;
    SuffixAutomaton() {
        st.push_back({{}, -1, 0});                              // the empty string
        st[0].next.fill(-1);
    }
    void extend(char ch) {
        int c = ch - 'a', cur = st.size();
        st.push_back({{}, 0, st[last].len + 1});
        st[cur].next.fill(-1);
        int p = last;
        while (p != -1 && st[p].next[c] == -1) st[p].next[c] = cur, p = st[p].link;
        if (p != -1) {
            int q = st[p].next[c];
            if (st[q].len == st[p].len + 1) {
                st[cur].link = q;                               // q already is the right class
            } else {
                int clone = st.size();
                st.push_back(State(st[q]));                     // copy first: push_back may move st[q]
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) st[p].next[c] = clone, p = st[p].link;
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
};
// every substring lies in exactly one state; a state holds the lengths link.len + 1 .. len
ll distinctSubstrings(const string& s) {
    SuffixAutomaton a;
    for (char c : s) a.extend(c);
    ll total = 0;
    for (int v = 1; v < (int)a.st.size(); ++v) total += a.st[v].len - a.st[a.st[v].link].len;
    return total;
}
// [endregion]
int main() {
    string s;
    cin >> s;
    cout << distinctSubstrings(s) << "\n";
}
