#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 1000037 + 103);
    int n = rng() % 9;
    for (int i = 0; i < n; ++i) {
        long long v = (long long)(rng() % 21) - 10;
        if (v == 0) v = 7;
        printf("%lld\n", v);
    }
    printf("0\n");
}
