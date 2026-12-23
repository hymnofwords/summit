#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 9067 + 79);
    int n = 1 + rng() % (rng() % 4 == 0 ? 20 : 10);
    int k = rng() % (n + 1);
    printf("%d %d\n", n, k);
}
