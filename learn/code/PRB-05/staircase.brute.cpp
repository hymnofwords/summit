#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<vector<int>, bool> memo;
bool wins(const vector<int>& a) {
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    bool result = false;
    for (size_t i = 0; i < a.size() && !result; ++i)
        for (int k = 1; k <= a[i]; ++k) {
            auto b = a;
            b[i] -= k;
            if (i > 0) b[i - 1] += k;
            if (!wins(b)) { result = true; break; }
        }
    return memo[a] = result;
}
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << (wins(a) ? "first" : "second") << "\n";
}
