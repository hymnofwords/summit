#include <cstdio>
#include <numeric>
int main() {
    printf("The gcd-sum S(12), grouped by the value of the gcd.\n\n| d = gcd(k, 12) | the k that give it | how many = phi(12/d) | contribution d x count |\n|:---:|:---|:---:|:---:|\n");
    int total = 0;
    for (int d = 1; d <= 12; ++d) {
        if (12 % d) continue;
        int c = 0;
        printf("| %d |", d);
        for (int k = 1; k <= 12; ++k) if (std::gcd(k, 12) == d) { printf(" %d", k); ++c; }
        printf(" | %d | %d |\n", c, d * c);
        total += d * c;
    }
    printf("\nThe total is %d.\n", total);
}
