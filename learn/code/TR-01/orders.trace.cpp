#include <bits/stdc++.h>
using namespace std;
// Inorder with a stack on a 7-node binary tree: what is on the stack, which node is taken.
int main() {
    int n = 7; vector<int> L = {0, 2, 4, 6, 0, 0, 0, 0}, R = {0, 3, 5, 7, 0, 0, 0, 0};
    (void)n;
    printf("tree: 1 has children 2 and 3; 2 has 4 and 5; 3 has 6 and 7\n\n| action | stack (top on the right) | output so far |\n|:---|:---|:---|\n");
    vector<int> st, out;
    auto sh = [&](const vector<int>& a) { string s = "["; for (size_t i = 0; i < a.size(); ++i) s += (i ? ", " : "") + to_string(a[i]); return s + "]"; };
    for (int v = 1; v || !st.empty();) {
        while (v) { st.push_back(v); printf("| dive left to %d | %s | %s |\n", v, sh(st).c_str(), sh(out).c_str()); v = L[v]; }
        v = st.back(); st.pop_back(); out.push_back(v);
        printf("| take %d, then go right | %s | %s |\n", v, sh(st).c_str(), sh(out).c_str());
        v = R[v];
    }
    printf("\nInorder: ");
    for (int v : out) printf("%d ", v);
    printf("\n");
}
