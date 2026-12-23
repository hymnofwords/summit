#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 1000000;                               // a path: node i is the child of node i - 1
    vector<vector<int>> child(n);
    for (int i = 1; i < n; ++i) child[i - 1].push_back(i);
    vector<int> depth(n, 0), todo{0};
    while (!todo.empty()) {
        int u = todo.back();
        todo.pop_back();
        for (int v : child[u]) { depth[v] = depth[u] + 1; todo.push_back(v); }
    }
    cout << "deepest node has depth " << depth[n - 1] << endl;
}
