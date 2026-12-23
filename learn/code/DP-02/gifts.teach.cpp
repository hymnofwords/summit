// Gift boxes, teaching version: a knapsack with a second limit. Each gift has a weight, a value and a fragile flag.
// Input: n, C, F, then n lines "w v f". Output: the largest total value with total weight at most C and at most F fragile gifts.
#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;
// [region solve]
// best[f][c] = largest value using at most f fragile gifts and total weight at most c, over the gifts looked at so far.
long long bestValue(int C, int F, const vector<int>& weight, const vector<long long>& value, const vector<int>& fragile) {
    vector<vector<long long>> best(F + 1, vector<long long>(C + 1, 0));
    for (size_t i = 0; i < weight.size(); ++i) {
        int usesFragile = fragile[i];
        for (int f = F; f >= usesFragile; --f)              // both limits go downwards, so this gift is used at most once
            for (int c = C; c >= weight[i]; --c)
                best[f][c] = max(best[f][c], best[f - usesFragile][c - weight[i]] + value[i]);
    }
    return best[F][C];
}
// [endregion]

int main() {
    int n, C, F;
    cin >> n >> C >> F;
    vector<int> weight(n), fragile(n);
    vector<long long> value(n);
    for (int i = 0; i < n; ++i) cin >> weight[i] >> value[i] >> fragile[i];
    cout << bestValue(C, F, weight, value, fragile) << "\n";
}
