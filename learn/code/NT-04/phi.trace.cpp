#include <cstdio>
#include <numeric>
int main() {
    printf("The fractions k/12 for k = 1..12, reduced.\n\n| k | gcd(k, 12) | reduced form | denominator |\n|:---:|:---:|:---:|:---:|\n");
    for (int k = 1; k <= 12; ++k) { int g = std::gcd(k, 12); printf("| %d | %d | %d/%d | %d |\n", k, g, k / g, 12 / g, 12 / g); }
}
