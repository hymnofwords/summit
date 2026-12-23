#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Two dice, given at least one six. Rows are the surviving outcomes.\n\n| outcome | sum | sum at least 10? |\n|:---:|:---:|:---:|\n");
    int given = 0, both = 0;
    for (int a = 1; a <= 6; ++a) for (int b = 1; b <= 6; ++b) if (a == 6 || b == 6) {
        ++given; both += a + b >= 10;
        printf("| (%d, %d) | %d | %s |\n", a, b, a + b, a + b >= 10 ? "yes" : "no");
    }
    printf("\n%d outcomes survive and %d of them qualify.\n", given, both);
}
