#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// n distinct non-negative integers whose xor is x, or empty if impossible
vector<int> distinctWithXor(int n, int x) {
    if (n == 1) return {x};
    if (n == 2) return x == 0 ? vector<int>{} : vector<int>{0, x};
    vector<int> a;
    int all = 0;
    for (int i = 1; i <= n - 3; ++i) a.push_back(i), all ^= i;
    const int A = 1 << 17, B = 1 << 18;                       // bits no small value uses
    if (all == x) a.push_back(A), a.push_back(B), a.push_back(A ^ B);
    else a.push_back(0), a.push_back(A), a.push_back(A ^ all ^ x);
    return a;
}
// [endregion]
int main() {
    int n, x;
    cin >> n >> x;
    vector<int> a = distinctWithXor(n, x);
    if (a.empty()) { cout << "NO\n"; return 0; }
    int v = 0;
    for (int y : a) v ^= y;
    bool ok = (int)a.size() == n && v == x && set<int>(a.begin(), a.end()).size() == a.size() && *min_element(a.begin(), a.end()) >= 0;
    cout << (ok ? "YES" : "BAD") << "\n";
}
