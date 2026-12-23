#include <bits/stdc++.h>
using namespace std;
int n;
vector<int> L, R;
vector<int> pre, in, post;
void go(int v) {
    if (!v) return;
    pre.push_back(v);
    go(L[v]);
    in.push_back(v);
    go(R[v]);
    post.push_back(v);
}
int main() {
    scanf("%d", &n);
    L.assign(n + 1, 0); R.assign(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%d %d", &L[i], &R[i]);
    go(1);
    for (auto* a : {&pre, &in, &post})
        for (size_t i = 0; i < a->size(); ++i) printf(i + 1 < a->size() ? "%d " : "%d\n", (*a)[i]);
}
