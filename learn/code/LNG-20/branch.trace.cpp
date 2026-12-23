#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Threshold 5. The mask is all ones when the value passes and all zeros when it does not.\n\n| value | x >= 5 | mask | value AND mask | total |\n|:---:|:---:|:---:|:---:|:---:|\n");
    long long total = 0;
    for (long long x : {7, 2, 9, 4}) { long long m = -(long long)(x >= 5); total += x & m; printf("| %lld | %d | %lld | %lld | %lld |\n", x, (int)(x >= 5), m, x & m, total); }
}
