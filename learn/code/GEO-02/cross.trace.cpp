#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("One horizontal segment at y = 2 from x = 1 to 5, one at y = 4 from x = 3 to 7, one vertical at x = 4 from y = 0 to 5.");
    puts("");
    puts("| x | event | active heights | count |");
    puts("|:---:|:---:|:---:|:---:|");
    puts("| 1 | open y = 2 | 2 | 0 |");
    puts("| 3 | open y = 4 | 2, 4 | 0 |");
    puts("| 4 | ask 0..5 | 2, 4 | 2 |");
    puts("| 5 | close y = 2 | 4 | 2 |");
    puts("| 7 | close y = 4 | none | 2 |");
}
