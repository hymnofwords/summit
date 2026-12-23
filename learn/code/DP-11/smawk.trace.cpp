#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Rows x = 1 4 8, columns y = 0 3 5 9, entry (x - y)^2.");
    puts("");
    puts("| row | 0 | 3 | 5 | 9 | argmin |");
    puts("|:---:|:---:|:---:|:---:|:---:|:---:|");
    puts("| 1 | 1 | 4 | 16 | 64 | column 0 |");
    puts("| 4 | 16 | 1 | 1 | 25 | column 1 |");
    puts("| 8 | 64 | 25 | 9 | 1 | column 3 |");
}
