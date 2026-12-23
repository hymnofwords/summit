#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Letters a and b; the pair bb is banned. Count strings by their last letter.\n\n| length | ending in a | ending in b | total |\n|:---:|:---:|:---:|:---:|\n| 1 | 1 | 1 | 2 |\n");
    long long a = 1, b = 1;
    for (int n = 2; n <= 6; ++n) { long long na = a + b, nb = a; a = na; b = nb; printf("| %d | %lld | %lld | %lld |\n", n, a, b, a + b); }
}
