#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n;
    scanf("%d", &n);
    vector<ll> h(n);
    for (auto& x : h) scanf("%lld", &x);
    vector<int> L(n), R(n), st;                              // L = first position of the stretch, R = one past its end
    for (int i = 0; i < n; ++i) {
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        L[i] = st.empty() ? 0 : st.back() + 1;
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; --i) {
        while (!st.empty() && h[st.back()] >= h[i]) st.pop_back();
        R[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    ll best = 0;
    for (int i = 0; i < n; ++i) best = max(best, h[i] * (R[i] - L[i]));
    printf("%lld\n", best);
}
