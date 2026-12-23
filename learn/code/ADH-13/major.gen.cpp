#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 5);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 200 : 9), major = rng() % 5, extra = rng() % (n - n / 2);
    vector<int> v;
    for (int i = 0; i < n / 2 + 1 + extra; ++i) v.push_back(major);
    while (static_cast<int>(v.size()) < n) v.push_back(rng() % 5);
    shuffle(v.begin(), v.end(), rng);
    printf("%d\n", n);
    for (int x : v) printf("%d ", x);
    puts("");
}
