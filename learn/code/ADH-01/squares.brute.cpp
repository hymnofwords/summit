// ADH-01.03 "Squares hiding in a grid", brute force: tries every size and every top-left corner. O(n^3).
#include <iostream>

// [region brute]
int main() {
    int n;
    std::cin >> n;
    long long count = 0;
    for (int k = 1; k <= n; k++)                 // side length of the square
        for (int r = 0; r + k <= n; r++)         // top row of the square
            for (int c = 0; c + k <= n; c++)     // left column of the square
                count++;
    std::cout << count << '\n';
    return 0;
}
// [endregion]
