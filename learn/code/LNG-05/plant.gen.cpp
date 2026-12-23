// LNG-05 inputs for plant
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    cout << up(rng() % 2 ? 300 : 1'000'000) << " " << up(101) - 1 << " " << up(31) - 1 << "\n";
}
