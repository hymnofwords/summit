#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    cin >> n;
    vector<int> a(n), ans(n), st;
    for (auto& x : a) cin >> x;
    // [region snippet]
    for (int i = 0; i < n; ++i) {
        for (; !st.empty() && a[st.back()] < a[i]; st.pop_back()) ans[st.back()] = i + 1;
        st.push_back(i);
    }
    // [endregion]
    for (int p : ans) cout << p << " ";
    cout << "\n";
}
