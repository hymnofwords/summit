// Three orders of a binary tree, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> L(n + 1, 0), R(n + 1, 0);
    for (int i = 1; i <= n; ++i) scanf("%d %d", &L[i], &R[i]);
    vector<int> pre, in, post, st;
    // [region snippet]
    st = {1};
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        pre.push_back(v);
        if (R[v]) st.push_back(R[v]);
        if (L[v]) st.push_back(L[v]);
    }
    st.clear();
    for (int v = 1; v || !st.empty();) {
        while (v) { st.push_back(v); v = L[v]; }
        v = st.back(); st.pop_back();
        in.push_back(v);
        v = R[v];
    }
    st = {1};
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        post.push_back(v);
        if (L[v]) st.push_back(L[v]);
        if (R[v]) st.push_back(R[v]);
    }
    reverse(post.begin(), post.end());
    // [endregion]
    for (auto* a : {&pre, &in, &post})
        for (size_t i = 0; i < a->size(); ++i) printf(i + 1 < a->size() ? "%d " : "%d\n", (*a)[i]);
}
