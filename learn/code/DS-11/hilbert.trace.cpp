#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Position along the curve for every point of a 4 by 4 square (rows are y, columns are x).\n\n| y \\ x | 0 | 1 | 2 | 3 |\n|:---:|:---:|:---:|:---:|:---:|\n");
    auto h = [](int x, int y) { int d = 0; for (int s = 2; s > 0; s >>= 1) { int rx = (x & s) > 0, ry = (y & s) > 0; d += s * s * ((3 * rx) ^ ry); if (!ry) { if (rx) x = s - 1 - x, y = s - 1 - y; swap(x, y); } x &= s - 1; y &= s - 1; } return d; };
    for (int y = 0; y < 4; ++y) { printf("| %d |", y); for (int x = 0; x < 4; ++x) printf(" %d |", h(x, y)); printf("\n"); }
}
