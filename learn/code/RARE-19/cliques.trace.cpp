#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("One candidate clique per vertex.");
    puts("");
    puts("| vertex | candidate | swallowed by a child? |");
    puts("|:---:|:---|:---:|");
    puts("| 4 | 4 | yes |");
    puts("| 3 | 3, 4 | yes |");
    puts("| 1 | 1, 3, 4 | no |");
    puts("| 2 | 2, 1, 3 | no |");
}
