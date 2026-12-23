#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007;
// [region reach]
// ways[i] = number of blocks in which a[i] is the chosen minimum (the leftmost one wins a tie)
vector<ll> minimumBlocks(const vector<ll>& a) {
    int n = (int)a.size();
    vector<int> left(n), right(n), st;
    for (int i = 0; i < n; ++i) {                     // nearest value <= a[i] on the left
        while (!st.empty() && a[st.back()] > a[i]) st.pop_back();
        left[i] = st.empty() ? -1 : st.back();
        st.push_back(i);
    }
    st.clear();
    for (int i = n - 1; i >= 0; --i) {                // nearest value < a[i] on the right
        while (!st.empty() && a[st.back()] >= a[i]) st.pop_back();
        right[i] = st.empty() ? n : st.back();
        st.push_back(i);
    }
    vector<ll> ways(n);
    for (int i = 0; i < n; ++i) ways[i] = (ll)(i - left[i]) * (right[i] - i);
    return ways;
}
ll sumOfMinimums(const vector<ll>& a) {
    vector<ll> ways = minimumBlocks(a);
    ll total = 0;
    for (size_t i = 0; i < a.size(); ++i)
        total = (total + (a[i] % MOD + MOD) % MOD * (ways[i] % MOD)) % MOD;
    return total;
}
// [endregion]
// [region cartesian]
// parent of every position in the tree whose root is the minimum; -1 for the root
vector<int> cartesianParents(const vector<ll>& a) {
    int n = (int)a.size();
    vector<int> parent(n, -1), spine;                 // spine = the right edge of the tree, top to bottom
    for (int i = 0; i < n; ++i) {
        int last = -1;
        while (!spine.empty() && a[spine.back()] > a[i]) last = spine.back(), spine.pop_back();
        if (last != -1) parent[last] = i;             // everything cut off hangs to the left of i
        if (!spine.empty()) parent[i] = spine.back();
        spine.push_back(i);
    }
    return parent;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<ll> a(n), neg(n);
    for (ll& x : a) cin >> x;
    for (int i = 0; i < n; ++i) neg[i] = -a[i];
    ll low = sumOfMinimums(a), high = (MOD - sumOfMinimums(neg)) % MOD;
    cout << low << " " << (high - low + MOD) % MOD << "\n";
    for (int p : cartesianParents(a)) cout << p << " ";
    cout << "\n";
}
