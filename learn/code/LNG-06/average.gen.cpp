// LNG-06 inputs for average: small numbers, odd and even, and numbers near 9 * 10^18.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    const long long MAX = 9000000000000000000LL;
    auto one = [&]() -> long long {
        int k = rng() % 3;
        return k == 0 ? (long long)(rng() % 10) : k == 1 ? MAX - (long long)(rng() % 10) : (long long)(rng() % (unsigned long long)(MAX + 1));
    };
    cout << one() << " " << one() << "\n";
}
