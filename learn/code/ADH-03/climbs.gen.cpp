#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 5003 + 17);
    int n = 1 + rng() % 8, k = rng() % n;
    printf("%d %d\n", n, k);
}
