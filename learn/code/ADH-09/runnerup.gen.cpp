#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 13);
    int n = 2 + rng() % (rng() % 5 == 0 ? 500 : 20);
    vector<int> v(n);
    iota(v.begin(), v.end(), 1);
    shuffle(v.begin(), v.end(), rng);
    printf("%d\n", n);
    for (int x : v) printf("%d ", x);
    puts("");
}
