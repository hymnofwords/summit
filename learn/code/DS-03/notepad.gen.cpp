#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4001 + 17);
    int q = 1 + rng() % 25;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) {
        int c = rng() % 10;
        if (c < 4) printf("T %c\n", 'a' + (int)(rng() % 3));
        else if (c < 6) puts("B");
        else if (c < 8) puts("U");
        else puts("R");
    }
}
