#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 6007 + 5);
    int mode = rng() % 3;
    long long range = mode == 0 ? 20 : mode == 1 ? 1000 : 1000000000;
    int n = 2 + rng() % 11;
    if (range < n) n = (int)range;
    int k = 2 + rng() % (n - 1);
    set<long long> s;
    while ((int)s.size() < n) s.insert(1 + rng() % range);
    vector<long long> v(s.begin(), s.end());
    shuffle(v.begin(), v.end(), rng);
    printf("%d %d\n", n, k);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", v[i]);
    printf("\n");
}
