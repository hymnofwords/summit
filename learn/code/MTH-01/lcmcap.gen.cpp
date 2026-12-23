#include <iostream>
#include <numeric>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937_64 rng(seed);
    auto bits = [&](int k) {                 // random number with up to k bits, at least 1
        long long v = (long long)(rng() >> (64 - k));
        return v < 1 ? 1LL : v;
    };
    int t = (int)(rng() % 20) + 1;
    cout << t << "\n";
    for (int i = 0; i < t; ++i) {
        int mode = (int)(rng() % 4);
        long long a, b;
        if (mode == 0) { a = bits(60); b = bits(60); }
        else if (mode == 1) { a = bits(31); b = bits(31); }
        else if (mode == 2) {
            long long g = bits(30);
            long long x = bits(15), y = bits(15);
            a = g * x; b = g * y;
        } else { a = bits(40); b = a * (long long)(rng() % 20 + 1); if (b > 1000000000000000000LL) b = a; }
        cout << a << " " << b << "\n";
    }
    return 0;
}
