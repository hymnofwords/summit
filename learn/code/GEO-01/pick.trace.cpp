#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("The triangle (0,0), (6,0), (0,3).\n\n| edge | step (dx, dy) | lattice steps gcd |\n|:---:|:---:|:---:|\n| (0,0) to (6,0) | (6,0) | 6 |\n| (6,0) to (0,3) | (-6,3) | 3 |\n| (0,3) to (0,0) | (0,-3) | 3 |\n");
    printf("\nBoundary points B = 12, twice the area 18. Interior I = (18 - 12 + 2) / 2 = %d.\n", (18 - 12 + 2) / 2);
}
