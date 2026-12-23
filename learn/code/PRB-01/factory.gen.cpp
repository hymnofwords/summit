#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = 1 + rng() % 5;
    printf("%d %d\n", k, 1 + (int)(rng() % k));
    for (int i = 0; i < k; ++i) printf("%d %d\n", 1 + (int)(rng() % 20), (int)(rng() % 3 ? rng() % 101 : 0));
}
