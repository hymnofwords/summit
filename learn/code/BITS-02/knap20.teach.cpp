// Best load of up to twenty items, teaching version.
// Input: n and W, then n lines "w v" (1 <= n <= 20, 1 <= w, v <= 10^9, 0 <= W <= 2 * 10^10). Output: the largest total value of a set of items whose total weight is at most W.
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// Every subset is an n-bit mask. weight[mask] and value[mask] come from the mask with its lowest bit removed,
// plus the item of that bit: one addition each, so all 2^n subsets cost 2^n steps in total.
ll bestLoad(const std::vector<ll>& w, const std::vector<ll>& v, ll W) {
    int n = w.size();
    std::vector<ll> weight(1 << n, 0), value(1 << n, 0);
    ll best = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
        int item = __builtin_ctz(mask);
        int rest = mask & (mask - 1);
        weight[mask] = weight[rest] + w[item];
        value[mask] = value[rest] + v[item];
        if (weight[mask] <= W && value[mask] > best) best = value[mask];
    }
    return best;
}
// [endregion]

int main() {
    int n;
    ll W;
    std::cin >> n >> W;
    std::vector<ll> w(n), v(n);
    for (int i = 0; i < n; ++i) std::cin >> w[i] >> v[i];
    std::cout << bestLoad(w, v, W) << "\n";
}
