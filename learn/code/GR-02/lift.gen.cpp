#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000099 + 28);
    int L = 1 + rng() % 30;
    printf("%d %d %d %d %d\n", L, 1 + (int)(rng() % L), 1 + (int)(rng() % L), 1 + (int)(rng() % 7), 1 + (int)(rng() % 7));
}
