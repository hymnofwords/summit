// Small products, teaching version.
// Input: n K, then n integers a_i >= 1. Output: how many contiguous segments have a product strictly below K.
#include <iostream>
#include <vector>

// [region solve]
// For every right end r, the segment [l, r] is good when its product is below K. Dropping elements from the
// left only lowers the product, so the best l for r+1 is never to the left of the best l for r: l only moves right.
long long countSmallProducts(const std::vector<long long>& a, long long K) {
    long long count = 0;
    long long product = 1;                       // product of a[l..r], 1 for an empty segment
    int l = 0;
    for (int r = 0; r < (int)a.size(); ++r) {
        product *= a[r];                         // a[r] joins the segment; product < K * a[r] <= 10^18 fits
        while (l <= r && product >= K) {         // too big: drop from the left until the segment is good again
            product /= a[l];
            ++l;
        }
        count += r - l + 1;                      // good segments ending at r start at l, l+1, ..., r
    }
    return count;
}
// [endregion]

int main() {
    int n;
    long long K;
    std::cin >> n >> K;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << countSmallProducts(a, K) << "\n";
}
