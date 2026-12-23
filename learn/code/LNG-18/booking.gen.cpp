#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6151 + 3);
    int q = 1 + rng() % 25, span = 4 + rng() % 25;
    printf("%d\n", q);
    while (q--) {
        int k = rng() % 10;
        if (k < 5) {
            int l = rng() % span, r = l + 1 + rng() % (1 + span / 4);
            printf("B %d %d\n", l, r);
        } else if (k < 7) printf("C %d\n", (int)(rng() % span));
        else printf("W %d\n", (int)(rng() % (span + 3)));
    }
}
