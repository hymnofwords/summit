#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 41);
    int n = 1 + rng() % 30, k = 1 + rng() % 8;
    vector<int> bad;
    for (int i = 1; i < n; ++i)
        if (rng() % 5 == 0) bad.push_back(i);
    printf("%d %d %d\n", n, k, (int)bad.size());
    for (size_t i = 0; i < bad.size(); ++i) printf("%d%c", bad[i], i + 1 < bad.size() ? ' ' : '\n');
    if (bad.empty()) putchar('\n');
}
