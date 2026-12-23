// LNG-05 inputs for path
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    if (rng() % 2) cout << up(60) << " " << up(60) << " " << up(20) - 1 << "\n";
    else cout << up(1'000'000'000) << " " << up(1'000'000'000) << " " << up(rng() % 2 ? 100'000 : 500'000'000) - 1 << "\n";
}
