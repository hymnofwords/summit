// LNG-05 inputs for leap
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    long long k = rng() % 4;
    cout << (k == 0 ? up(3000) : k == 1 ? up(40) * 100 : k == 2 ? up(1000) * 4 : up(1'000'000'000)) << "\n";
}
