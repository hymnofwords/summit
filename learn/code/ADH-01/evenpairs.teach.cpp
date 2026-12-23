// ADH-01.01 worked example "Even-sum pairs", teaching version.
// Input: n (1 <= n <= 2*10^5), then a[1..n] with 1 <= a[i] <= 10^9.
// Print the number of pairs (i, j) with i < j whose sum a[i] + a[j] is even.
#include <iostream>
#include <vector>

// [region evenpairs]
long long evenSumPairs(const std::vector<long long>& a) {
    long long evens = 0, odds = 0;
    for (long long x : a) {
        if (x % 2 == 0) evens++;
        else odds++;
    }
    // even + even and odd + odd are even; a pair is two different positions,
    // so c numbers of one kind make c * (c - 1) / 2 pairs.
    return evens * (evens - 1) / 2 + odds * (odds - 1) / 2;
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << evenSumPairs(a) << '\n';
    return 0;
}
