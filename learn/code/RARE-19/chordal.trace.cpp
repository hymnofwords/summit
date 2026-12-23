#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Edges 1-2, 2-3, 3-4, 4-1 and the diagonal 1-3.");
    puts("");
    puts("| visit | earlier neighbours (latest first) | joined to the first? |");
    puts("|:---:|:---|:---:|");
    puts("| 4 | none | yes |");
    puts("| 3 | 4 | yes |");
    puts("| 1 | 3, 4 | yes |");
    puts("| 2 | 1, 3 | yes |");
}
