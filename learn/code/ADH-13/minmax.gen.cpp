#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 10);
    const int n = 1 + rng() % (rng() % 5 == 0 ? 300 : 9);
    vector<int> a(n);
    iota(a.begin(), a.end(), 1);
    shuffle(a.begin(), a.end(), rng);
    printf("%d\n", n);
    for (int v : a) printf("%d ", v);
    puts("");
}
