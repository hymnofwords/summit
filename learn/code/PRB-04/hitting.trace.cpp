#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Path 0 - 1 - 2, target 2.");
    puts("");
    puts("| vertex | equation | value |");
    puts("|:---:|:---|:---:|");
    puts("| 0 | h0 = 1 + h1 | 4 |");
    puts("| 1 | h1 = 1 + (h0 + h2)/2 | 3 |");
    puts("| 2 | h2 = 0 | 0 |");
}
