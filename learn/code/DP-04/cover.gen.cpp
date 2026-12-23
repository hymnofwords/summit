#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int m = 1 + rng() % 6, n = rng() % 10;
    printf("%d %d\n", m, n);
    for (int i = 0; i < n; ++i) {
        vector<int> s;
        for (int j = 1; j <= m; ++j) if (rng() % 3 == 0) s.push_back(j);
        printf("%d %d", 1 + (int)(rng() % 40), (int)s.size());
        for (int v : s) printf(" %d", v);
        printf("\n");
    }
}
