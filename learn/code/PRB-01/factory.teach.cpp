// Input: k j, then k lines "share percent". Output: chance of a defect, and the chance it came from machine j (or -1).
#include <bits/stdc++.h>
using namespace std;
string fraction(long long p, long long q) { long long g = gcd(p, q); return to_string(p / g) + "/" + to_string(q / g); }
// [region solve]
pair<string, string> defectAndSource(const vector<pair<int, int>>& machine, int j) {
    long long shares = 0, bad = 0;                     // count in hundredths of a share
    for (auto [share, percent] : machine) {
        shares += share;
        bad += 1LL * share * percent;                  // branch probability: share, then defect
    }
    string any = fraction(bad, shares * 100);
    if (bad == 0) return {any, "-1"};
    long long fromJ = 1LL * machine[j - 1].first * machine[j - 1].second;
    return {any, fraction(fromJ, bad)};                // Bayes: its branch over all bad branches
}
// [endregion]
int main() {
    int k, j;
    cin >> k >> j;
    vector<pair<int, int>> m(k);
    for (auto& [s, d] : m) cin >> s >> d;
    auto [any, from] = defectAndSource(m, j);
    cout << any << " " << from << "\n";
}
