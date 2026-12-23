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
// 1-based position where each pattern first starts in the text, or -1
vector<int> firstPositions(const string& text, const vector<string>& pats) {
    AhoCorasick ac;
    vector<int> end;
    for (auto& p : pats) end.push_back(ac.insert(p));
    ac.build();
    vector<int> firstEnd(ac.next.size(), INT_MAX);
    int v = 0;
    for (int i = 0; i < (int)text.size(); ++i) {
        v = ac.next[v][text[i] - 'a'];
        firstEnd[v] = min(firstEnd[v], i);
    }
    for (int i = (int)ac.order.size() - 1; i > 0; --i)
        firstEnd[ac.link[ac.order[i]]] = min(firstEnd[ac.link[ac.order[i]]], firstEnd[ac.order[i]]);
    vector<int> answer;
    for (int j = 0; j < (int)pats.size(); ++j)
        answer.push_back(firstEnd[end[j]] == INT_MAX ? -1 : firstEnd[end[j]] - (int)pats[j].size() + 2);
    return answer;
}
// [endregion]
int main() {
    string text;
    int m;
    cin >> text >> m;
    vector<string> pats(m);
    for (auto& p : pats) cin >> p;
    for (int x : firstPositions(text, pats)) cout << x << "\n";
}
