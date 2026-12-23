#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
// [region snippet]
// suffix automaton: number of distinct substrings after each appended letter
struct Automaton {
    struct State { int len, link; map<char, int> next; };
    vector<State> st{{0, -1, {}}};
    int last = 0;
    ll distinct = 0;
    void add(char c) {
        int cur = st.size();
        st.push_back({st[last].len + 1, 0, {}});
        int p = last;
        while (p >= 0 && !st[p].next.count(c)) st[p].next[c] = cur, p = st[p].link;
        if (p >= 0) {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) st[cur].link = q;
            else {
                int clone = st.size();
                State copy = st[q];                  // same edges and link, shorter maximum length
                copy.len = st[p].len + 1;
                st.push_back(copy);
                while (p >= 0 && st[p].next[c] == q) st[p].next[c] = clone, p = st[p].link;
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
        distinct += st[cur].len - st[st[cur].link].len;   // substrings that are new
    }
};
// [endregion]
int main() {
    string s;
    cin >> s;
    Automaton a;
    for (char c : s) a.add(c), cout << a.distinct << " ";
    cout << "\n";
}
