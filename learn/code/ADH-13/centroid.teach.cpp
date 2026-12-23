// A token hides on a vertex of a known tree; "? v" names the neighbour of v that leads to it.
#include <bits/stdc++.h>
#include "judge.h"
#include "centroid.hpp"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    vector<vector<int>> adj(n + 1);
    for (int i = 1; i < n; ++i) {
        int a, b;
        in >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    const int found = CentroidSearch(adj).find([&](int v) {
        out << "? " << v << endl;
        int towards;
        in >> towards;
        return towards;
    });
    out << "! " << found << endl;
}
// [endregion]

int main() {
    int n, target;
    cin >> n >> target;
    vector<pair<int, int>> edges(n - 1);
    vector<vector<int>> adj(n + 1);
    for (auto& [a, b] : edges) {
        cin >> a >> b;
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    vector<int> parent(n + 1, 0), order{target};             // root the tree at the target
    for (size_t i = 0; i < order.size(); ++i)
        for (int u : adj[order[i]])
            if (u != parent[order[i]]) { parent[u] = order[i]; order.push_back(u); }
    int asked = 0, answer = -1;
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '!') { answer = stoi(line.substr(2)); return {}; }
        ++asked;
        return {to_string(parent[stoi(line.substr(2))])};
    });
    judge.send(to_string(n));
    for (auto [a, b] : edges) judge.send(to_string(a) + " " + to_string(b));
    solve(judge.in, judge.out);
    int limit = 0;
    while ((2 << limit) <= n) ++limit;                       // floor of log2 n
    cout << answer << (!judge.starved && asked <= limit ? " ok" : " over") << "\n";
}
