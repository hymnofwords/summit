// LNG-05 inputs for gap
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    int t = up(5); cout << t << "\n";
    while (t--) { long long hi = rng() % 2 ? 9 : 1'000'000'000'000'000'000; cout << up(hi) << " " << up(hi) << "\n"; }
}
