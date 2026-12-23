#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 4243 + 41);
    int pairs = rng() % 7, mode = rng() % 3;
    set<unsigned long long> used;
    auto draw = [&]() {
        for (;;) {
            unsigned long long v = mode == 0 ? rng() % 30 : mode == 1 ? rng() % 1000000007ULL : (rng() >> 4) % 1000000000000000000ULL;
            if (used.insert(v).second) return v;
        }
    };
    vector<unsigned long long> a;
    for (int i = 0; i < pairs; ++i) { auto v = draw(); a.push_back(v); a.push_back(v); }
    a.push_back(draw()); a.push_back(draw());
    shuffle(a.begin(), a.end(), rng);
    printf("%zu\n", a.size());
    for (size_t i = 0; i < a.size(); ++i) printf("%llu%c", a[i], i + 1 < a.size() ? ' ' : '\n');
}
