#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Sweep over (0,0), (3,4), (4,0), (5,1) from left to right. Distances are squared.");
    puts("");
    puts("| new point | kept in the strip | best so far |");
    puts("|:---:|:---:|:---:|");
    puts("| (0,0) | none | infinite |");
    puts("| (3,4) | (0,0) | 25 |");
    puts("| (4,0) | (0,0) (3,4) | 16 |");
    puts("| (5,1) | (3,4) (4,0) | 2 |");
}
