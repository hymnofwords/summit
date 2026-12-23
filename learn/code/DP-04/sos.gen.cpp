#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = rng() % 7;
    printf("%d\n", k);
    for (int i = 0; i < (1 << k); ++i) printf("%d ", (int)(rng() % 201) - 100);
    printf("\n");
}
