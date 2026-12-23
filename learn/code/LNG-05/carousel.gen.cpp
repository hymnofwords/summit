// LNG-05 inputs for carousel
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    long long k = up(rng() % 2 ? 9 : 1'000'000'000'000'000'000), m = up(rng() % 2 ? 40 : 1'000'000'000'000'000'000);
    cout << k << " " << up(k) << " " << (rng() % 2 ? m : -m) << "\n";
}
