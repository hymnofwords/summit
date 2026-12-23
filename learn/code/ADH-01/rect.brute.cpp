// ADH-01.06 "Rectangles in a grid", brute force: every top-left corner and every width and height. O(n^4).
#include <iostream>

int main() {
    int n;
    std::cin >> n;
    long long count = 0;
    for (int r = 0; r < n; r++)
        for (int c = 0; c < n; c++)
            for (int h = 1; r + h <= n; h++)
                for (int w = 1; c + w <= n; w++) count++;
    std::cout << count << '\n';
    return 0;
}
