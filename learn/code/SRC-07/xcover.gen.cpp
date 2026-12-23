#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 49979687 + 5);
    int n = 1 + rng() % 8, m = 1 + rng() % 14;
    printf("%d %d\n", n, m);
    bool plant = rng() % 2;                              // half the time, plant a real cover so that answers above 0 are common
    vector<int> owner(n);
    int groups = 1 + rng() % n;
    for (int i = 0; i < n; ++i) owner[i] = rng() % groups;
    for (int i = 0; i < m; ++i) {
        vector<int> el;
        if (plant && i < groups) { for (int j = 0; j < n; ++j) if (owner[j] == i) el.push_back(j + 1); }
        else for (int j = 1; j <= n; ++j) if (rng() % 3 == 0) el.push_back(j);
        if (el.empty()) el.push_back(1 + rng() % n);
        printf("%d", (int)el.size());
        for (int x : el) printf(" %d", x);
        printf("\n");
    }
}
