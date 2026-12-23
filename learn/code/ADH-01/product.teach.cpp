// ADH-01.05 worked example "The two biggest numbers", teaching version (the fixed rule).
// Input: n (2 <= n <= 2*10^5), then a[1..n] with |a[i]| <= 10^9.
// Print the largest product a[i] * a[j] over two different positions i != j.
#include <algorithm>
#include <iostream>
#include <vector>

// [region product]
long long bestProduct(std::vector<long long> a) {
    std::sort(a.begin(), a.end());
    int n = (int)a.size();
    long long twoLargest = a[n - 1] * a[n - 2];
    long long twoSmallest = a[0] * a[1];     // two negatives can beat everything
    return std::max(twoLargest, twoSmallest);
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << bestProduct(a) << '\n';
    return 0;
}
