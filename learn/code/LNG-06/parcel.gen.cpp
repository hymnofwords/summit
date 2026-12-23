// LNG-06 inputs for parcel: weights near the limits, small weights and very heavy ones.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    int limits[] = {2000, 10000, 30000};
    long long w;
    if (rng() % 2) w = limits[rng() % 3] + (long long)(rng() % 5) - 2;
    else w = up(rng() % 2 ? 40000 : 1000000);
    cout << w << "\n";
}
