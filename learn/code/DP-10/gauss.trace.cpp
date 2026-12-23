#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("A path 0, 1, 2 with target 2.");
    puts("");
    puts("| vertex | equation | value |");
    puts("|:---:|:---|:---:|");
    puts("| 2 | E = 0 | 0 |");
    puts("| 1 | E = 1 + (E0 + E2) / 2 | 3 |");
    puts("| 0 | E = 1 + E1 | 4 |");
}
