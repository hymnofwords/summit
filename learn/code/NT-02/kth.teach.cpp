// k-th smallest divisor, teaching version.
// Input: N and Q, then Q lines "x k" (1 <= x <= N <= 10^6). Output per line: the k-th smallest divisor of x, or -1 if x has fewer.
#include <iostream>
#include <vector>

// [region solve]
// The harmonic loop: every d is added to the list of each of its multiples. Going through d in increasing order
// keeps every list sorted without any sorting. Total work: N/1 + N/2 + ... + N/N, about N ln N.
std::vector<std::vector<int>> divisorLists(int n) {
    std::vector<std::vector<int>> divisors(n + 1);
    for (int d = 1; d <= n; ++d)
        for (int m = d; m <= n; m += d) divisors[m].push_back(d);
    return divisors;
}
// [endregion]

int main() {
    int n, q;
    std::cin >> n >> q;
    std::vector<std::vector<int>> divisors = divisorLists(n);
    while (q--) {
        int x, k;
        std::cin >> x >> k;
        std::cout << (k <= (int)divisors[x].size() ? divisors[x][k - 1] : -1) << "\n";
    }
}
