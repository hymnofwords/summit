#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Path S-X 1, then two ways X-Y (2, or 1+1 through Z), then Y-T 1.");
    puts("");
    puts("| gap between distances | arcs covering it | every path uses them |");
    puts("|:---:|:---:|:---:|");
    puts("| 0 to 1 | 1 | yes |");
    puts("| 1 to 2 | 2 | no |");
    puts("| 2 to 3 | 2 | no |");
    puts("| 3 to 4 | 1 | yes |");
}
