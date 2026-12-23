#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Z values of the sequence 1 2 1 2 1: each entry says how far the suffix agrees with the start.");
    puts("");
    puts("| position | suffix | z |");
    puts("|:---:|:---|:---:|");
    puts("| 0 | 1 2 1 2 1 | 5 |");
    puts("| 1 | 2 1 2 1 | 0 |");
    puts("| 2 | 1 2 1 | 3 |");
    puts("| 3 | 2 1 | 0 |");
    puts("| 4 | 1 | 1 |");
}
