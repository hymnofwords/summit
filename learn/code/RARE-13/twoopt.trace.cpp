#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Square of side 10, tour (0,0) (10,10) (10,0) (0,10). Reverse positions 1 to 2.");
    puts("");
    puts("| edge | length | status |");
    puts("|:---|:---:|:---|");
    puts("| (0,0)-(10,10) | 14 | removed |");
    puts("| (10,0)-(0,10) | 14 | removed |");
    puts("| (0,0)-(10,0) | 10 | added |");
    puts("| (10,10)-(0,10) | 10 | added |");
    puts("| total | 48 to 40 | change -8 |");
}
