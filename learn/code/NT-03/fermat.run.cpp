#include <bits/stdc++.h>
using namespace std;
// Fermat's recipe a^(m-2) on a prime modulus (17) and on a composite one (15): where does a * a^(m-2) equal 1?
int pw(int b, int e, int m) { int r = 1 % m; for (b %= m; e; e >>= 1, b = b * b % m) if (e & 1) r = r * b % m; return r; }
int main() {
    for (int m : {17, 15}) {
        int good = 0, total = 0;
        printf("modulus %d: a * a^(m-2) mod m for a = 1..%d\n\n| a | a^(m-2) mod m | a * that mod m | works? |\n|---:|---:|---:|:---:|\n", m, m - 1);
        for (int a = 1; a < m; ++a) {
            int x = pw(a, m - 2, m), prod = a * x % m;
            printf("| %d | %d | %d | %s |\n", a, x, prod, prod == 1 ? "yes" : "no");
            good += prod == 1; ++total;
        }
        printf("\n%d of %d values of a work\n\n", good, total);
    }
}
