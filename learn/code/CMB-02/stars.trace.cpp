#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Four identical stickers into three labelled boxes (x1 + x2 + x3 = 4). A star is a sticker, a bar, written / here, is a wall between boxes.\n\n| # | x1 x2 x3 | string |\n|:---:|:---:|:---:|\n");
    int n = 4, row = 0;
    for (int a = 0; a <= n; ++a) for (int b = 0; a + b <= n; ++b) {
        int c = n - a - b;
        printf("| %d | %d %d %d | `%s/%s/%s` |\n", ++row, a, b, c, string(a, '*').c_str(), string(b, '*').c_str(), string(c, '*').c_str());
    }
    printf("\n%d rows, and C(6, 2) = 15.\n", row);
}
