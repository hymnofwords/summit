#include <bits/stdc++.h>
using namespace std;
int main() {
    int mu[5] = {0, 1, -1, -1, 0};
    printf("Coprime pairs with both sides from 1 to 4.\n\n| d | mu(d) | pairs both divisible by d | contribution |\n|:---:|:---:|:---:|:---:|\n");
    int total = 0;
    for (int d = 1; d <= 4; ++d) { int c = (4 / d) * (4 / d); total += mu[d] * c; printf("| %d | %d | %d | %d |\n", d, mu[d], c, mu[d] * c); }
    printf("\nTotal %d of the 16 pairs.\n", total);
}
