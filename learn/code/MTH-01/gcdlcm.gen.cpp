#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int t = uniform_int_distribution<int>(1, 20)(rng);
    cout << t << "\n";
    for (int i = 0; i < t; ++i) {
        int mode = uniform_int_distribution<int>(0, 3)(rng);
        long long a, b;
        if (mode == 0) { a = uniform_int_distribution<int>(1, 30)(rng); b = uniform_int_distribution<int>(1, 30)(rng); }
        else if (mode == 1) { a = uniform_int_distribution<int>(1, 600)(rng); b = uniform_int_distribution<int>(1, 600)(rng); }
        else if (mode == 2) {
            long long g = uniform_int_distribution<int>(1, 40)(rng);
            a = g * uniform_int_distribution<int>(1, 30)(rng);
            b = g * uniform_int_distribution<int>(1, 30)(rng);
        } else { a = uniform_int_distribution<int>(1, 40)(rng); b = a * uniform_int_distribution<int>(1, 15)(rng); }
        cout << a << " " << b << "\n";
    }
    return 0;
}
