// ADH-01.07 worked example "Even product stretches", teaching version.
// Input: n (1 <= n <= 2*10^5), then a[1..n] with 1 <= a[i] <= 10^9.
// Print how many stretches a[l..r] (1 <= l <= r <= n) have an even product.
#include <iostream>
#include <vector>

// [region evenprod]
long long evenProductStretches(const std::vector<long long>& a) {
    long long n = (long long)a.size();
    long long all = n * (n + 1) / 2;          // every stretch
    long long oddStretches = 0, run = 0;      // run = length of the current block of odd numbers
    for (long long x : a) {
        if (x % 2 == 1) {
            run++;
            oddStretches += run;              // the odd stretches that end here: one per start in the run
        } else {
            run = 0;                          // an even number breaks every odd stretch through it
        }
    }
    return all - oddStretches;                // count the opposite, then subtract
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << evenProductStretches(a) << '\n';
    return 0;
}
