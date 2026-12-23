#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("k = 1: inner sums are triangular numbers.\n\n| i | inner | outer |\n|:---:|:---:|:---:|");
    int inner = 0, outer = 0;
    for (int i = 1; i <= 4; ++i) inner += i, outer += inner, printf("| %d | %d | %d |\n", i, inner, outer);
}
