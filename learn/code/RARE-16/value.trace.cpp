#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Edges 0-1 and 0-2 cost 10, 1-2 and 2-1 cost 1.");
    puts("");
    puts("| round | cheapest entries | cycle | paid so far |");
    puts("|:---:|:---|:---:|:---:|");
    puts("| 1 | 2 to 1 (1), 1 to 2 (1) | 1 and 2 | 2 |");
    puts("| 2 | 0 to C (10 - 1 = 9) | none | 11 |");
}
