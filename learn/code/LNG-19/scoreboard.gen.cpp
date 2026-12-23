#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 8311 + 47);
    int n = 1 + rng() % 9, mode = rng() % 3;
    vector<string> pool = {"ann", "bob", "cy", "dee", "eli", "fay", "gus", "hal", "ivy", "jo", "kim"};
    shuffle(pool.begin(), pool.end(), rng);
    printf("%d\n", n);
    for (int i = 0; i < n; ++i) {
        int s = mode == 0 ? rng() % 3 : mode == 1 ? rng() % 8 : 5;
        long long p = mode == 2 ? (long long)(rng() % 2) * 100 : (long long)(rng() % 5) * 10;
        if (rng() % 7 == 0) p = 1000000000000LL - (long long)(rng() % 3);
        printf("%s %d %lld\n", pool[i].c_str(), s, p);
    }
}
