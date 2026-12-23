#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Source 0, edge 0-1 cap 5, edge 1-2 cap 3.");
    puts("");
    puts("| step | excess at 1 | sink |");
    puts("|:---|:---:|:---:|");
    puts("| saturate source | 5 | 0 |");
    puts("| push to sink | 2 | 3 |");
    puts("| return rest | 0 | 3 |");
}
