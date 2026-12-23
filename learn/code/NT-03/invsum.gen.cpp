#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 179424673 + 6);
    long long ps[] = {2, 3, 5, 7, 11, 13, 101, 1009, 99991, 998244353, 1000000007};
    long long p = ps[rng() % 11];
    long long n = 1 + rng() % (p - 1 < 300 ? p - 1 : 300);
    printf("%lld %lld\n", p, n);
}
