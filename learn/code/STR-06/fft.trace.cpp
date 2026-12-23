#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    puts("Pattern a?c on abcabc: the sum at each start.");
    puts("");
    puts("| start | window | sum |");
    puts("|:---:|:---:|:---:|");
    puts("| 0 | abc | 0 |");
    puts("| 1 | bca | > 0 |");
    puts("| 2 | cab | > 0 |");
    puts("| 3 | abc | 0 |");
}
