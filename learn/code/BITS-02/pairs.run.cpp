#include <bits/stdc++.h>
using namespace std;
// How much work do the loops over subsets, over (mask, submask) pairs and over all pairs of masks do?
int main() {
    printf("| n | subsets 2^n | (mask, submask) pairs 3^n | all pairs of masks 4^n |\n|---:|---:|---:|---:|\n");
    for (int n : {5, 10, 12, 15, 18, 20}) {
        long long two = 1LL << n, three = 1, four = 1LL << (2 * n);
        for (int i = 0; i < n; ++i) three *= 3;
        printf("| %d | %lld | %lld | %lld |\n", n, two, three, four);
    }
    // verify the count of 3^n by really running the loop for n = 12
    long long pairs = 0; int n = 12;
    for (int mask = 0; mask < (1 << n); ++mask) for (int sub = mask;; sub = (sub - 1) & mask) { ++pairs; if (!sub) break; }
    printf("\ncounted by the loop for n = 12: %lld pairs (3^12 = 531441)\n", pairs);
}
