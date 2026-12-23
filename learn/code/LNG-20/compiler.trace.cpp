#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Counting the one bits of 44 by removing the lowest one each round.\n\n| round | x before | x AND (x-1) |\n|:---:|:---:|:---:|\n");
    int round = 0;
    for (unsigned x = 44; x; x &= x - 1) printf("| %d | %u | %u |\n", ++round, x, x & (x - 1));
}
