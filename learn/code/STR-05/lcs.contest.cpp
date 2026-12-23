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
// length of the longest string that is a substring of both s and t
int longestCommon(const string& s, const string& t) {
    SuffixAutomaton a;
    for (char c : s) a.extend(c);
    int v = 0, len = 0, best = 0;
    for (char ch : t) {
        int c = ch - 'a';
        while (v && a.st[v].next[c] < 0) v = a.st[v].link, len = a.st[v].len;   // drop letters from the front
        if (a.st[v].next[c] >= 0) v = a.st[v].next[c], ++len;
        best = max(best, len);
    }
    return best;
}
// [endregion]
int main() {
    string s, t;
    cin >> s >> t;
    cout << longestCommon(s, t) << "\n";
}
