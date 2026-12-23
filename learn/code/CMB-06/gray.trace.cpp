#include <bits/stdc++.h>
using namespace std;
int main() {
    puts("Three-bit reflected Gray code.");
    puts("");
    puts("| i | i in binary | i ^ (i >> 1) | bit flipped |");
    puts("|:---:|:---:|:---:|:---:|");
    puts("| 0 | 000 | 000 | - |");
    puts("| 1 | 001 | 001 | 0 |");
    puts("| 2 | 010 | 011 | 1 |");
    puts("| 3 | 011 | 010 | 0 |");
    puts("| 4 | 100 | 110 | 2 |");
    puts("| 5 | 101 | 111 | 0 |");
    puts("| 6 | 110 | 101 | 1 |");
    puts("| 7 | 111 | 100 | 0 |");
}
