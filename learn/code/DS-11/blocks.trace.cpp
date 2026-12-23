#include <bits/stdc++.h>
using namespace std;
int main() {
    int a[9] = {5, 8, 6, 3, 9, 2, 7, 4, 1};
    printf("Array 5 8 6 3 9 2 7 4 1, blocks of 3. Minimum of positions 1 to 7 (counting from 0).\n\n| piece read | how | value | best so far |\n|:---|:---|:---:|:---:|\n");
    int best = 100;
    auto row = [&](const char* what, const char* how, int v) { best = min(best, v); printf("| %s | %s | %d | %d |\n", what, how, v, best); };
    row("position 1", "single element", a[1]); row("position 2", "single element", a[2]); row("block 1 (positions 3-5)", "stored minimum", 2); row("position 6", "single element", a[6]); row("position 7", "single element", a[7]);
}
