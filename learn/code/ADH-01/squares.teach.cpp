// ADH-01.03 worked example "Squares hiding in a grid", teaching version.
// Input: n (1 <= n <= 10^6). A square board is cut into n x n unit cells.
// Print how many squares of any size can be traced along the grid lines.
#include <iostream>

// [region squares]
long long countSquares(long long n) {
    // A k x k square fits in (n - k + 1) positions across and (n - k + 1) down,
    // so the total is 1^2 + 2^2 + ... + n^2 = n(n + 1)(2n + 1) / 6.
    return n * (n + 1) * (2 * n + 1) / 6;   // n(n+1)(2n+1) <= 2.000003 * 10^18 fits in long long
}
// [endregion]

int main() {
    long long n;
    std::cin >> n;
    std::cout << countSquares(n) << '\n';
    return 0;
}
