// LNG-06 inputs for middle: tiny ranges (many ties) and values up to 10^18 of both signs.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    bool small = rng() % 2;
    auto one = [&]() -> long long {
        long long v = small ? (long long)(rng() % 3) : (long long)(rng() % 1000000000000000001ULL);
        return rng() % 2 ? -v : v;
    };
    cout << one() << " " << one() << " " << one() << "\n";
}
