#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
struct Cut {
    ll weight;
    vector<int> side;                  // the original vertices on one shore
};
// w is a symmetric matrix of non-negative weights with at least two vertices
Cut stoerWagner(vector<vector<ll>> w) {
    int n = w.size();
    vector<vector<int>> group(n);      // original vertices merged into each node
    vector<int> alive;
    for (int v = 0; v < n; ++v) group[v] = {v}, alive.push_back(v);
    Cut best{LLONG_MAX, {}};
    while (alive.size() > 1) {
        vector<ll> pull(n, 0);         // total weight from the chosen set to each node
        vector<int> chosen(n, 0);
        int prev = -1, last = -1;
        for (size_t step = 0; step < alive.size(); ++step) {
            int next = -1;
            for (int v : alive)
                if (!chosen[v] && (next < 0 || pull[v] > pull[next])) next = v;
            chosen[next] = 1;
            prev = last, last = next;
            if (step + 1 == alive.size()) break;
            for (int v : alive)
                if (!chosen[v]) pull[v] += w[next][v];
        }
        if (pull[last] < best.weight) best = {pull[last], group[last]};   // cut of this phase
        for (int v : alive)                                              // merge last into prev
            if (v != prev && v != last) w[prev][v] += w[last][v], w[v][prev] = w[prev][v];
        group[prev].insert(group[prev].end(), group[last].begin(), group[last].end());
        alive.erase(find(alive.begin(), alive.end(), last));
    }
    return best;
}
// split along cuts lighter than k until no group has one; return the number of groups left
int countClusters(const vector<vector<ll>>& w, vector<int> vertices, ll k) {
    int n = vertices.size();
    if (n < 2) return n;
    vector<vector<ll>> sub(n, vector<ll>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) sub[i][j] = w[vertices[i]][vertices[j]];
    Cut c = stoerWagner(sub);
    if (c.weight >= k) return 1;
    vector<char> inSide(n, 0);
    for (int i : c.side) inSide[i] = 1;
    vector<int> left, right;
    for (int i = 0; i < n; ++i) (inSide[i] ? left : right).push_back(vertices[i]);
    return countClusters(w, left, k) + countClusters(w, right, k);
}
// [endregion]
int main() {
    int n, m;
    cin >> n >> m;
    vector<vector<ll>> w(n, vector<ll>(n, 0));
    while (m--) {
        int a, b;
        ll c;
        cin >> a >> b >> c;
        if (a != b) w[a][b] += c, w[b][a] += c;
    }
    ll k;
    cin >> k;
    vector<int> all(n);
    iota(all.begin(), all.end(), 0);
    cout << countClusters(w, all, k) << "\n";
}
