#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    int q = uniform_int_distribution<int>(1, 10)(rng);
    cout << q << '\n';
    for (int i = 0; i < q; i++) {
        long long a = uniform_int_distribution<long long>(-1000000000000LL, 1000000000000LL)(rng);
        long long b = uniform_int_distribution<long long>(-1000000000000LL, 1000000000000LL)(rng);
        cout << a << ' ' << b << '\n';
    }
}
