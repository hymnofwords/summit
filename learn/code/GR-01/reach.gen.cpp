#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9000011 + 9);
    int N = rng() % 4 == 0 ? 1 + rng() % 12 : 1 + rng() % 400;
    printf("%d\n", N);
}
