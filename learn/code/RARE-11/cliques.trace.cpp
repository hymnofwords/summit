#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main() {
    puts("A path 0 - 1 - 2.");
    puts("");
    puts("| set | ways | partitions |");
    puts("|:---:|:---:|:---|");
    puts("| empty | 1 | nothing |");
    puts("| {0} | 1 | 0 |");
    puts("| {0,1} | 2 | 0 1, or 01 |");
    puts("| {0,1,2} | 3 | 0 1 2, 01 2, 0 12 |");
}
