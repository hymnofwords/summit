#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = 1 + rng() % 5;
    printf("%d %d\n", k, (int)(rng() % 25));
    for (int i = 0; i < k; ++i) printf("%d ", (int)(rng() % 4));
    printf("\n");
}
