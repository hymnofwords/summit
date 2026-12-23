#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("2 x 2 board: a single loop.");
    puts("");
    puts("| cell | profile (0 = no plug) | ways |");
    puts("|:---:|:---|:---:|");
    puts("| (0,0) | 1 1 0 | 1 |");
    puts("| (0,1) | 1 1 0 | 1 |");
    puts("| new row | 0 1 1 (shifted) | 1 |");
    puts("| (1,0) | 0 1 1 | 1 |");
    puts("| (1,1) | close the loop | 1 |");
}
