#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 9);
    int n = 1 + rng() % (rng() % 4 == 0 ? 3000 : 60);
    printf("%d %d\n", n, 1 + (int)(rng() % (n + 1)));
}
