#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    long long hi = rng() % 3 == 0 ? 3 : rng() % 2 ? 1000 : 1'000'000'000'000'000'000;
    for (int i = 0; i < 3; i++) cout << (long long)(rng() % (2 * hi + 1)) - hi << (i < 2 ? " " : "\n");
}
