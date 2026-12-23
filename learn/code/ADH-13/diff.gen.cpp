#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 3);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 300 : 8);
    vector<int> p(n);
    iota(p.begin(), p.end(), 1);
    shuffle(p.begin(), p.end(), rng);
    printf("%d\n", n);
    for (int v : p) printf("%d ", v);
    puts("");
}
