#include <bits/stdc++.h>
using namespace std;
vector<int> out;
void go(vector<int> pre, vector<int> in) {
    if (pre.empty()) return;
    int root = pre[0];
    size_t k = find(in.begin(), in.end(), root) - in.begin();
    go(vector<int>(pre.begin() + 1, pre.begin() + 1 + k), vector<int>(in.begin(), in.begin() + k));
    go(vector<int>(pre.begin() + 1 + k, pre.end()), vector<int>(in.begin() + k + 1, in.end()));
    out.push_back(root);
}
int main() {
    int n;
    scanf("%d", &n);
    vector<int> pre(n), in(n);
    for (int& x : pre) scanf("%d", &x);
    for (int& x : in) scanf("%d", &x);
    go(pre, in);
    for (int i = 0; i < n; ++i) printf(i + 1 < n ? "%d " : "%d\n", out[i]);
}
