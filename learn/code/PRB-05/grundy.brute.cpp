#include <bits/stdc++.h>
using namespace std;
using ll = long long;
map<vector<int>, bool> memo;
bool wins(vector<int> a) {
    sort(a.begin(), a.end());
    auto it = memo.find(a);
    if (it != memo.end()) return it->second;
    bool result = false;
    for (size_t i = 0; i < a.size() && !result; ++i)
        for (int part = 1; 2 * part < a[i]; ++part) {
            auto b = a;
            b[i] = a[i] - part;
            b.push_back(part);
            if (!wins(b)) { result = true; break; }
        }
    return memo[a] = result;
}
int main() {
    int k;
    cin >> k;
    vector<int> a(k);
    for (int& x : a) cin >> x;
    cout << (wins(a) ? "first" : "second") << "\n";
}
