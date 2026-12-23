#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % 40, shape = rng() % 3;
    vector<int> id(n); iota(id.begin(), id.end(), 1); shuffle(id.begin() + 1, id.end(), rng);
    printf("%d\n", n);
    for (int i = 1; i < n; ++i) {
        int p = shape == 0 ? i - 1 : shape == 1 ? (int)(rng() % i) : max(0, i - 1 - (int)(rng() % 3));
        if (rng() % 2) printf("%d %d", id[p], id[i]); else printf("%d %d", id[i], id[p]);
        printf(" %d", 1 + (int)(rng() % 50));
        printf("\n");
    }
    printf("12\n");
    for (int i = 0; i < 12; ++i) printf("%d %d\n", 1 + (int)(rng() % n), 1 + (int)(rng() % n));
}
