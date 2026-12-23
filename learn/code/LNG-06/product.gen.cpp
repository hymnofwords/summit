// LNG-06 inputs for product: zeros, small values and values up to 10^18, both signs.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto one = [&]() -> long long {
        int k = rng() % 4;
        long long v = k == 0 ? 0 : k == 1 ? (long long)(rng() % 10) : (long long)(rng() % 1000000000000000000ULL) + 1;
        return rng() % 2 ? -v : v;
    };
    cout << one() << " " << one() << "\n";
}
