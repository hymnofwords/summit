#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Strings of length 6 over 2 letters. Only divisors of 6 take part.\n\n| d | mu(d) | strings with period 6/d | term |\n|:---:|:---:|:---:|:---:|\n");
    int ds[4] = {1, 2, 3, 6}, mu[4] = {1, -1, -1, 1}, total = 0;
    for (int i = 0; i < 4; ++i) { int c = 1 << (6 / ds[i]); total += mu[i] * c; printf("| %d | %d | %d | %d |\n", ds[i], mu[i], c, mu[i] * c); }
    printf("\nSum of the terms: %d.\n", total);
}
