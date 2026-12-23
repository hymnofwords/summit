#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto big = [&] { long long hi = 1; for (int k = rng() % 19; k > 0; k--) hi *= 10; return (long long)(rng() % (2 * hi + 1)) - hi; };
    cout << big() << " "; cout << big() << "\n";
}
