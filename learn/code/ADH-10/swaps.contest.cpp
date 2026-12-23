#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// [region snippet]
// the fewest swaps that sort a permutation of 0..n-1, listed in order
vector<pair<int, int>> sortingSwaps(vector<int> p) {
    vector<pair<int, int>> out;
    for (int i = 0; i < (int)p.size(); ++i)
        while (p[i] != i) {                  // send the value at i home; each swap fixes one element
            int j = p[i];
            out.push_back({i, j});
            swap(p[i], p[j]);
        }
    return out;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> p(n);
    for (int& x : p) cin >> x, --x;
    auto s = sortingSwaps(p);
    for (auto [i, j] : s) swap(p[i], p[j]);
    cout << (is_sorted(p.begin(), p.end()) ? (int)s.size() : -1) << "\n";
}
