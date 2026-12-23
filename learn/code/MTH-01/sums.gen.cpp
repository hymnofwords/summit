#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int hi = uniform_int_distribution<int>(0, 2)(rng) == 0 ? 20 : 200000;
    int n = uniform_int_distribution<int>(0, hi)(rng);
    int k = uniform_int_distribution<int>(1, uniform_int_distribution<int>(0, 1)(rng) ? 10 : 5000)(rng);
    cout << n << " " << k << "\n";
    return 0;
}
