// Example problem E1 of CMB-01.07 "A multiple-of-n stretch", teaching version.
// Input: n (1 <= n <= 2*10^5), then a[1..n] with |a[i]| <= 10^9.
// A stretch a[l..r] (1 <= l <= r <= n) whose sum is divisible by n always exists. Print the shortest one
// as "l r"; if there are several of that length, the one with the smallest l.
#include <iostream>
#include <vector>

// [region stretch]
void shortestStretch(const std::vector<long long>& a, int& bestL, int& bestR) {
    int n = (int)a.size();
    std::vector<int> last(n, -1);       // last[x] = the latest j with prefix(j) mod n == x, or -1
    long long prefix = 0;               // prefix(j) mod n, kept between 0 and n - 1
    last[0] = 0;                        // the empty prefix: prefix(0) = 0
    bestL = -1;
    bestR = -1;
    for (int j = 1; j <= n; j++) {
        prefix = ((prefix + a[j - 1]) % n + n) % n;
        int i = last[prefix];
        if (i != -1) {                  // prefix(i) == prefix(j): a[i+1..j] has a sum divisible by n
            if (bestL == -1 || j - i < bestR - bestL + 1) {   // strictly shorter: keeps the smallest l
                bestL = i + 1;
                bestR = j;
            }
        }
        last[prefix] = j;               // the latest j gives the shortest stretch ending later
    }
}
// [endregion]

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    int l, r;
    shortestStretch(a, l, r);
    std::cout << l << ' ' << r << '\n';
    return 0;
}
