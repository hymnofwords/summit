// LNG-05 inputs for tanks
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    long long hi = rng() % 2 ? 40 : 1'000'000'000'000'000'000;
    cout << up(hi) - 1 << " " << up(hi) - 1 << " " << up(20) - 1 << "\n";
}
