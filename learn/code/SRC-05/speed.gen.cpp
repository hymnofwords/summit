#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7919 + 13);
    int mode = rng() % 3, n = 1 + rng() % (mode == 0 ? 3 : 9);
    int maxp = mode == 0 ? 8 : mode == 1 ? 30 : 60;
    vector<long long> p(n);
    long long sum = 0;
    for (auto& v : p) { v = 1 + rng() % maxp; sum += v; }
    long long H = n + rng() % (sum - n + 2);          // from n (needs the biggest speed) up to about the total (speed 1)
    printf("%d %lld\n", n, H);
    for (int i = 0; i < n; ++i) printf(i ? " %lld" : "%lld", p[i]);
    printf("\n");
}
