#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Coprime pairs with 1..6 on both sides.\n\n| d | mu(d) | pairs with both divisible by d | term |\n|:---:|:---:|:---:|:---:|\n");
    int mu[7] = {0, 1, -1, -1, 0, -1, 1}, total = 0;
    for (int d = 1; d <= 6; ++d) { int c = (6 / d) * (6 / d); total += mu[d] * c; printf("| %d | %d | %d | %d |\n", d, mu[d], c, mu[d] * c); }
    printf("\nSum of the terms: %d coprime pairs.\n", total);
}
