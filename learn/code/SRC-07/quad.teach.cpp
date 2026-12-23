// Four lists, teaching version.
// Input: n (1 <= n <= 1000), then four lines of n integers A, B, C, D (absolute values up to 10^9).
// Output: the number of quadruples (i, j, k, l) with A[i] + B[j] + C[k] + D[l] = 0.
#include <algorithm>
#include <iostream>
#include <vector>

// [region solve]
typedef long long ll;

// The number of elements of the sorted list v that equal x: two binary searches, one for each end of the run of x.
ll countEqual(const std::vector<ll>& v, ll x) {
    auto firstAtLeast = [&](ll y) {
        size_t lo = 0, hi = v.size();
        while (lo < hi) {
            size_t mid = (lo + hi) / 2;
            if (v[mid] < y) lo = mid + 1; else hi = mid;
        }
        return lo;
    };
    return (ll)(firstAtLeast(x + 1) - firstAtLeast(x));
}

// Split the four lists into two halves: all sums a + b on one side, all sums c + d on the other.
// A quadruple is good when (a + b) + (c + d) = 0, i.e. when the pair sums are opposite numbers.
ll countQuadruples(const std::vector<ll>& A, const std::vector<ll>& B, const std::vector<ll>& C, const std::vector<ll>& D) {
    std::vector<ll> left;
    for (ll a : A) for (ll b : B) left.push_back(a + b);
    std::sort(left.begin(), left.end());
    ll total = 0;
    for (ll c : C)
        for (ll d : D) total += countEqual(left, -(c + d));      // how many pairs (a, b) have a + b = -(c + d)
    return total;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<ll> A(n), B(n), C(n), D(n);
    for (auto* v : {&A, &B, &C, &D}) for (ll& x : *v) std::cin >> x;
    std::cout << countQuadruples(A, B, C, D) << "\n";
}
