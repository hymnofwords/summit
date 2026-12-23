#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct AhoCorasick {                                             // lower-case letters
    vector<array<int, 26>> next;
    vector<int> link, order;
    AhoCorasick() { fresh(); }
    int fresh() {
        next.emplace_back();
        next.back().fill(0);
        link.push_back(0);
        return next.size() - 1;
    }
    int insert(const string& p) {                                // returns the node where p ends
        int v = 0;
        for (char c : p) {
            if (!next[v][c - 'a']) {
                int u = fresh();                                 // may move the table
                next[v][c - 'a'] = u;
            }
            v = next[v][c - 'a'];
        }
        return v;
    }
    void build() {                                               // breadth first: links and missing edges
        order = {0};
        for (size_t h = 0; h < order.size(); ++h) {
            int v = order[h];
            for (int c = 0; c < 26; ++c) {
                int u = next[v][c];
                if (u) {
                    link[u] = v ? next[link[v]][c] : 0;
                    order.push_back(u);
                } else {
                    next[v][c] = next[link[v]][c];
                }
            }
        }
    }
};
// for every pattern, the length of the longest proper suffix of it that is also a node of the trie
vector<int> linkDepths(const vector<string>& pats) {
    AhoCorasick ac;
    vector<int> end;
    for (auto& p : pats) end.push_back(ac.insert(p));
    ac.build();
    vector<int> depth(ac.next.size(), 0);
    for (int v : ac.order)
        for (int c = 0; c < 26; ++c) {
            int u = ac.next[v][c];
            if (u && depth[u] == 0 && u != 0) depth[u] = depth[v] + 1;   // the first visit is along a trie edge
        }
    vector<int> answer;
    for (int e : end) answer.push_back(depth[ac.link[e]]);
    return answer;
}
// [endregion]
int main() {
    string text;
    int m;
    cin >> text >> m;
    vector<string> pats(m);
    for (auto& p : pats) cin >> p;
    for (int d : linkDepths(pats)) cout << d << " ";
    cout << "\n";
}
