#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int t = uniform_int_distribution<int>(1, 25)(rng);
    cout << t << "\n";
    for (int i = 0; i < t; ++i) {
        int mode = uniform_int_distribution<int>(0, 3)(rng);
        long long n;
        if (mode == 0) n = uniform_int_distribution<int>(0, 60)(rng);
        else if (mode == 1) n = uniform_int_distribution<int>(0, 20000)(rng);
        else if (mode == 2) {
            long long p = uniform_int_distribution<int>(2, 140)(rng);   // squares and near-squares
            n = p * p + uniform_int_distribution<int>(-1, 1)(rng);
        } else {
            long long a = uniform_int_distribution<int>(2, 140)(rng), b = uniform_int_distribution<int>(2, 140)(rng);
            n = a * b;
        }
        cout << n << (i + 1 < t ? ' ' : '\n');
    }
    return 0;
}
