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
// how often each pattern occurs: count the prefixes that end in a state, then push counts up the links
vector<ll> occurrences(const string& s, const vector<string>& pats) {
    SuffixAutomaton a;
    vector<int> prefixState;
    for (char c : s) a.extend(c), prefixState.push_back(a.last);
    vector<ll> ends(a.st.size(), 0);
    for (int v : prefixState) ends[v] = 1;                      // clones start at 0
    vector<int> order(a.st.size());
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&](int x, int y) { return a.st[x].len > a.st[y].len; });
    for (int v : order)
        if (a.st[v].link >= 0) ends[a.st[v].link] += ends[v];
    vector<ll> answer;
    for (const string& p : pats) {
        int v = 0;
        for (char c : p) {
            v = a.st[v].next[c - 'a'];
            if (v < 0) break;
        }
        answer.push_back(v < 0 ? 0 : ends[v]);
    }
    return answer;
}
// [endregion]
int main() {
    string s;
    int m;
    cin >> s >> m;
    vector<string> pats(m);
    for (auto& p : pats) cin >> p;
    for (ll c : occurrences(s, pats)) cout << c << "\n";
}
