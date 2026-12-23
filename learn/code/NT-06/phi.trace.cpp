#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("The sieve up to 10.\n\n| i | phi(i) | prefix sum |\n|:---:|:---:|:---:|\n");
    int total = 0;
    for (int i = 1; i <= 10; ++i) { int c = 0; for (int j = 1; j <= i; ++j) c += gcd(i, j) == 1; total += c; printf("| %d | %d | %d |\n", i, c, total); }
}
