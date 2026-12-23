#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9007 + 23);
    int q = 1 + rng() % 30, span = 2 + rng() % 14;
    printf("%d\n", q);
    while (q--) {
        int k = rng() % 10;
        int x = (int)(rng() % span) - 3;
        if (k < 4) printf("I %d\n", x);
        else if (k < 6) printf("D %d\n", x);
        else if (k < 8) printf("K %d\n", (int)(rng() % (span + 2)));
        else printf("R %d\n", x);
    }
}
