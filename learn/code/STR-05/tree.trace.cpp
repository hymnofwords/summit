#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Sorted suffixes of aba with the end marker.");
    puts("");
    puts("| suffix | shared with previous | new letters | nodes added |");
    puts("|:---|:---:|:---:|:---|");
    puts("| $ | 0 | 1 | leaf |");
    puts("| a$ | 0 | 2 | leaf |");
    puts("| aba$ | 1 | 3 | branch a, leaf |");
    puts("| ba$ | 0 | 3 | leaf |");
}
