#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A = `[[1,2],[3,4]]` and B = `[[5,6],[7,8]]`.\n\n| cell | row of A | column of B | sum | value |\n|:---:|:---:|:---:|:---|:---:|\n");
    int a[2][2] = {{1, 2}, {3, 4}}, b[2][2] = {{5, 6}, {7, 8}};
    for (int i = 0; i < 2; ++i) for (int j = 0; j < 2; ++j)
        printf("| (%d,%d) | %d %d | %d %d | %dx%d + %dx%d | %d |\n", i + 1, j + 1, a[i][0], a[i][1], b[0][j], b[1][j], a[i][0], b[0][j], a[i][1], b[1][j], a[i][0] * b[0][j] + a[i][1] * b[1][j]);
}
