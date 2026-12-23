#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Items (weight, value): first half (3,4) (5,6), second half (4,5) (6,9). Capacity 10.");
    puts("");
    puts("| half A state | best partner in B | total |");
    puts("|:---:|:---:|:---:|");
    puts("| (0,0) | (10,14) | 14 |");
    puts("| (3,4) | (6,9) | 13 |");
    puts("| (5,6) | (4,5) | 11 |");
    puts("| (8,10) | (0,0) | 10 |");
}
