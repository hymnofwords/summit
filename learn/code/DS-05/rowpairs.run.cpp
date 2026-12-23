#include <bits/stdc++.h>
using namespace std;
// Work for the best rectangle in an n x n grid: squashing every pair of rows costs n^2 / 2 pairs times n columns,
// against looking at every rectangle and summing it with a prefix table (n^4 / 4 rectangles).
int main() {
    printf("| n | row pairs | steps of the row-pair method (pairs x columns) | rectangles |\n|---:|---:|---:|---:|\n");
    for (long long n : {50, 100, 200, 400}) {
        long long pairs = 0;
        for (long long top = 0; top < n; ++top) pairs += n - top;
        long long rects = pairs * pairs;
        printf("| %lld | %lld | %lld | %lld |\n", n, pairs, pairs * n, rects);
    }
}
