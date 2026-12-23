#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 2000003 + 42);
    printf("%lld\n", 1 + (long long)(rng() % 3000));
}
