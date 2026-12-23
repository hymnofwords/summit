// LNG-05 inputs for lamps
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    long long hi = rng() % 2 ? 60 : 1'000'000'000'000'000'000, a = up(hi), b = up(hi);
    cout << min(a, b) << " " << max(a, b) << " " << up(rng() % 2 ? 9 : hi) << "\n";
}
