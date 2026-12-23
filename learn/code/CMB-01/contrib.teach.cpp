// Example problem E1 of CMB-01.05 "Sum of all stretch totals", teaching version.
// Input: n (1 <= n <= 2*10^5), then a[0..n-1] with |a[i]| <= 10^9.
// A stretch is a block a[l..r] of consecutive elements, 0 <= l <= r < n. Print the sum of the totals
// of all n(n+1)/2 stretches, modulo 10^9 + 7 (as a number from 0 to 10^9 + 6).
#include <iostream>
#include <vector>

const long long MOD = 1000000007;

// [region contribution]
long long sumOfAllStretches(const std::vector<long long>& a) {
    long long n = (long long)a.size();
    long long answer = 0;
    for (long long i = 0; i < n; i++) {
        long long covering = (i + 1) % MOD * ((n - i) % MOD) % MOD;   // stretches with l <= i <= r
        long long value = (a[i] % MOD + MOD) % MOD;                   // a[i] as a remainder, also if negative
        answer = (answer + value * covering) % MOD;                   // a[i] counted once per covering stretch
    }
    return answer;
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    std::cout << sumOfAllStretches(a) << '\n';
    return 0;
}
