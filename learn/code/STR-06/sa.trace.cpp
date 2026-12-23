#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
int main() {
    puts("Sorted suffixes of banana.");
    puts("");
    puts("| rank | start | suffix | overlap with next |");
    puts("|:---:|:---:|:---|:---:|");
    puts("| 0 | 5 | a | 1 |");
    puts("| 1 | 3 | ana | 3 |");
    puts("| 2 | 1 | anana | 0 |");
    puts("| 3 | 0 | banana | 0 |");
    puts("| 4 | 4 | na | 2 |");
    puts("| 5 | 2 | nana | - |");
}
