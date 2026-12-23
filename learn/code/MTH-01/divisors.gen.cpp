#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int mode = uniform_int_distribution<int>(0, 3)(rng);
    long long n;
    if (mode == 0) n = uniform_int_distribution<int>(1, 100)(rng);
    else if (mode == 1) n = uniform_int_distribution<int>(1, 20000)(rng);
    else if (mode == 2) { long long p = uniform_int_distribution<int>(1, 140)(rng); n = p * p; }
    else n = (long long)uniform_int_distribution<int>(1, 60)(rng) * uniform_int_distribution<int>(1, 300)(rng);
    cout << n << "\n";
    return 0;
}
