#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    const char* names[4] = {"char", "short", "int", "longlong"};
    long long hi = R(0, 2) == 0 ? 100 : R(0, 1) ? 10000 : 1000000000;
    long long r = R(1, hi), c = R(1, hi);
    if (R(0, 4) == 0) { r = 1LL << R(10, 14); c = 1LL << R(10, 14); if (R(0, 1)) ++c; }
    cout << names[R(0, 3)] << " " << r << " " << c << " " << (R(0, 1) ? 256 : R(1, 1024)) << "\n";
}
