#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int t = uniform_int_distribution<int>(1, 25)(rng);
    cout << t << "\n";
    for (int i = 0; i < t; ++i) {
        int a = uniform_int_distribution<int>(-2000, 2000)(rng);
        int m = uniform_int_distribution<int>(1, uniform_int_distribution<int>(0, 1)(rng) ? 7 : 60)(rng);
        if (uniform_int_distribution<int>(0, 5)(rng) == 0) a = -m * uniform_int_distribution<int>(0, 20)(rng);  // exact multiples
        cout << a << " " << m << "\n";
    }
    return 0;
}
