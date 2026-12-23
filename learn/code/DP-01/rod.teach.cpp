// Cutting a rod, teaching version.
// Input: n, then prices p_1 .. p_n: a piece of length i sells for p_i. Cut a rod of length n into whole-number pieces
// (any number of pieces, cutting is free, pieces may repeat) so that the total selling price is as large as possible.
// Output that price.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
long long bestRevenue(const vector<long long>& price) {      // price[1..n]
    int n = (int)price.size() - 1;
    // best[len] = the largest revenue from a rod of length len
    vector<long long> best(n + 1, 0);
    for (int len = 1; len <= n; ++len)
        for (int first = 1; first <= len; ++first)           // the first piece has length `first`; the rest is a smaller rod
            best[len] = max(best[len], price[first] + best[len - first]);
    return best[n];
}
// [endregion]

int main() {
    int n;
    cin >> n;
    vector<long long> price(n + 1, 0);
    for (int i = 1; i <= n; ++i) cin >> price[i];
    cout << bestRevenue(price) << "\n";
}
