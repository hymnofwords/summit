// Rebuild a binary tree from preorder and inorder, contest version (no deep recursion).
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> pre(n), in(n);
    for (int& x : pre) scanf("%d", &x);
    for (int& x : in) scanf("%d", &x);
    vector<int> L(n + 1, 0), R(n + 1, 0), post, st;
    // [region snippet]
    st = {pre[0]};
    int j = 0;
    for (int i = 1; i < n; ++i) {
        int x = pre[i], last = 0;
        while (!st.empty() && st.back() == in[j]) { last = st.back(); st.pop_back(); ++j; }
        if (last) R[last] = x; else L[st.back()] = x;
        st.push_back(x);
    }
    // [endregion]
    st = {pre[0]};
    while (!st.empty()) {
        int v = st.back(); st.pop_back();
        post.push_back(v);
        if (L[v]) st.push_back(L[v]);
        if (R[v]) st.push_back(R[v]);
    }
    reverse(post.begin(), post.end());
    for (int i = 0; i < n; ++i) printf(i + 1 < n ? "%d " : "%d\n", post[i]);
}
