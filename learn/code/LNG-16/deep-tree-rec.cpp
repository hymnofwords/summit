#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> child;
vector<int> depth;

void go(int u) {
    for (int v : child[u]) { depth[v] = depth[u] + 1; go(v); }
}

int main() {
    int n = 1000000;                               // the same path as before
    child.assign(n, {});
    depth.assign(n, 0);
    for (int i = 1; i < n; ++i) child[i - 1].push_back(i);
    cout << "built the tree" << endl;
    go(0);
    cout << "deepest node has depth " << depth[n - 1] << endl;
}
