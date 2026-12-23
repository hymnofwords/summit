#include <bits/stdc++.h>
using namespace std;
// Why not print the real answer: how many digits n! has.
int main() {
    printf("| n | digits of n! | memory for the exact value |\n|---:|---:|---:|\n");
    for (long long n : {20LL, 25LL, 100LL, 1000LL, 100000LL, 1000000LL}) {
        double digits = floor(lgamma((double)n + 1) / log(10.0)) + 1;
        double bytes = digits * log2(10.0) / 8;
        if (bytes < 1024) printf("| %lld | %.0f | about %.0f bytes |\n", n, digits, ceil(bytes));
        else if (bytes < 1048576) printf("| %lld | %.0f | about %.1f KB |\n", n, digits, bytes / 1024);
        else printf("| %lld | %.0f | about %.2f MB |\n", n, digits, bytes / 1048576);
    }
}
