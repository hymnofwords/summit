// ADH-01.04 worked example "Pairs with a sum divisible by 3", teaching version.
// Input: n (1 <= n <= 2*10^5), then a[1..n] with 1 <= a[i] <= 10^9.
// Print the number of pairs (i, j) with i < j such that a[i] + a[j] is divisible by 3.
#include <iostream>
#include <vector>

// [region mod3pairs]
long long pairsDivisibleBy3(const std::vector<long long>& a) {
    long long cnt[3] = {0, 0, 0};        // cnt[r] = how many numbers leave remainder r
    for (long long x : a) cnt[x % 3]++;
    // 0 + 0 and 1 + 2 are the only remainder pairs that add up to a multiple of 3
    return cnt[0] * (cnt[0] - 1) / 2 + cnt[1] * cnt[2];
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << pairsDivisibleBy3(a) << '\n';
    return 0;
}
