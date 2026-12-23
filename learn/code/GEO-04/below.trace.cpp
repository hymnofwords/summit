#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Segments s0 from (0,0) to (10,0) and s1 from (2,3) to (8,3); query (5,2).");
    puts("");
    puts("| x | event | active set, bottom to top |");
    puts("|:---:|:---|:---|");
    puts("| 0 | add s0 | s0 |");
    puts("| 2 | add s1 | s0, s1 |");
    puts("| 5 | ask (5,2) | answer s0 |");
    puts("| 8 | remove s1 | s0 |");
    puts("| 10 | remove s0 | empty |");
}
