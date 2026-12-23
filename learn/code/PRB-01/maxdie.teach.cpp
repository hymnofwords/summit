// Input: k m. Roll k dice with faces 1..m. Output: for v = 1..m, how many of the m^k rolls have maximum v.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
vector<long long> maxCounts(int k, int m) {
    auto ipow = [&](long long base) { long long r = 1; for (int i = 0; i < k; ++i) r *= base; return r; };
    vector<long long> count;
    for (int v = 1; v <= m; ++v)
        count.push_back(ipow(v) - ipow(v - 1));        // "all <= v" minus "all <= v - 1"
    return count;
}
// [endregion]
int main() {
    int k, m;
    cin >> k >> m;
    for (long long c : maxCounts(k, m)) cout << c << " ";
    cout << "\n";
}
