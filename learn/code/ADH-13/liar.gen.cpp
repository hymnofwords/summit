#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000003 + 1);
    const int n = 1 + rng() % (rng() % 4 == 0 ? 600 : 20);
    printf("%d %d %d\n", n, int(1 + rng() % n), int(rng() % 18));
}
