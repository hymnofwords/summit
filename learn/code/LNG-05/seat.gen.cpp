// LNG-05 inputs for seat
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    if (rng() % 2) cout << up(60) << " " << up(12) << "\n";
    else if (rng() % 2) { long long k = up(1'000'000'000), r = up(1'000'000'000); cout << k * r + (long long)(rng() % 3) - 1 + (k * r == 1) << " " << k << "\n"; }
    else cout << up(1'000'000'000'000'000'000) << " " << up(1'000'000'000'000'000'000) << "\n";
}
