#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Clauses: (a or b), (not a or c), (not b or not c). Each row is one guess.\n\n| a | b | c | a or b | not a or c | not b or not c | works |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n");
    for (int m = 0; m < 8; ++m) {
        int a = m & 1, b = m >> 1 & 1, c = m >> 2 & 1;
        int x = a || b, y = !a || c, z = !b || !c;
        printf("| %d | %d | %d | %d | %d | %d | %s |\n", a, b, c, x, y, z, x && y && z ? "yes" : "no");
    }
}
