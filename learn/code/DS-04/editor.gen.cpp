#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9587 + 103);
    int q = 1 + rng() % 16, mode = rng() % 3;
    printf("%d\n", q);
    for (int i = 0; i < q; ++i) {
        int r = rng() % 10;
        if (mode == 0 ? r < 6 : mode == 1 ? r < 3 : r < 8) printf("I %c\n", 'a' + (int)(rng() % 4));
        else if (r % 3 == 0) puts("L");
        else if (r % 3 == 1) puts("R");
        else puts("B");
    }
}
