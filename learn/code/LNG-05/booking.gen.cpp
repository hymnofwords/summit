// LNG-05 inputs for booking
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    auto up = [&](long long hi) { return (long long)(rng() % (unsigned long long)hi) + 1; };
    int t = up(6); cout << t << "\n";
    while (t--) {
        long long hi = rng() % 4 ? 9 : 1'000'000'000'000'000'000, v[4];
        for (int i = 0; i < 4; i += 2) { do { v[i] = up(hi) - 1; v[i + 1] = up(hi) - 1; } while (v[i] == v[i + 1]); if (v[i] > v[i + 1]) swap(v[i], v[i + 1]); }
        cout << v[0] << " " << v[1] << " " << v[2] << " " << v[3] << "\n";
    }
}
