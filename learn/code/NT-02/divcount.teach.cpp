// Divisors inside the array, teaching version.
// Input: n, then n numbers a_i (1 <= a_i <= 10^6). Output: for each a_i, how many elements of the array (itself included,
// repeats counted) divide a_i.
#include <iostream>
#include <vector>

// [region solve]
// present[d] = how many array elements equal d. Every value d that occurs hands its count to all its multiples.
std::vector<long long> dividersInArray(const std::vector<int>& a, int top) {
    std::vector<long long> present(top + 1, 0), dividers(top + 1, 0);
    for (int x : a) ++present[x];
    for (int d = 1; d <= top; ++d)
        if (present[d])
            for (int m = d; m <= top; m += d) dividers[m] += present[d];
    return dividers;
}
// [endregion]

int main() {
    int n;
    std::cin >> n;
    std::vector<int> a(n);
    int top = 1;
    for (int& x : a) { std::cin >> x; top = std::max(top, x); }
    std::vector<long long> dividers = dividersInArray(a, top);
    for (int x : a) std::cout << dividers[x] << "\n";
}
