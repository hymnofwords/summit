// ADH-01.06 example "Rectangles in a grid", teaching version.
// Input: n (1 <= n <= 5*10^4). A square board is cut into n x n unit cells.
// Print how many rectangles of any size (squares included) can be traced along the grid lines.
#include <iostream>

// [region rect]
long long countRectangles(long long n) {
    // A rectangle is fixed by two of the n + 1 vertical lines and two of the n + 1 horizontal lines.
    long long pairsOfLines = (n + 1) * n / 2;
    return pairsOfLines * pairsOfLines;      // at n = 5*10^4: about 1.56 * 10^18, still fits
}
// [endregion]

int main() {
    long long n;
    std::cin >> n;
    std::cout << countRectangles(n) << '\n';
    return 0;
}
