#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("2 x 3 board, one cell at a time.");
    puts("");
    puts("| cell | reachable masks (bit = column) |");
    puts("|:---:|:---|");
    puts("| (0,0) | 001, 010 |");
    puts("| (0,1) | 000, 011, 101 |");
    puts("| (0,2) | 001, 100, 111 |");
    puts("| (1,0) | 000 (1 way), 110 (2 ways) |");
    puts("| (1,1) | 100 (3 ways) |");
    puts("| (1,2) | 000 (3 ways) |");
}
