#include <cstdio>
int main() {
    long long n = 20, s = 0;
    printf("Blocks of equal quotient for n = 20.\n\n| l | quotient q = 20 / l | r = 20 / q | length | adds q x length |\n|:---:|:---:|:---:|:---:|:---:|\n");
    for (long long l = 1, r; l <= n; l = r + 1) {
        long long q = n / l;
        r = n / q;
        s += q * (r - l + 1);
        printf("| %lld | %lld | %lld | %lld | %lld |\n", l, q, r, r - l + 1, q * (r - l + 1));
    }
    printf("\nThe sum of floor(20/i) for i = 1..20 is %lld.\n", s);
}
