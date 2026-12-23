// LNG-05 inputs for ride
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    int n = up(12), l = up(5) + 115;
    cout << n << " " << l << "\n";
    for (int i = 0; i < n; i++) cout << up(9) + 113 << " \n"[i == n - 1];
}
