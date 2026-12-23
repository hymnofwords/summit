#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    int q = uniform_int_distribution<int>(1, 10)(rng);
    cout << q << '\n';
    for (int i = 0; i < q; i++) {
        int pick = uniform_int_distribution<int>(0, 2)(rng);
        long long x = (pick == 0) ? uniform_int_distribution<long long>(-5, 30)(rng)
                    : (pick == 1) ? uniform_int_distribution<long long>(1, 10000)(rng)
                                  : uniform_int_distribution<long long>(100000, 1000000)(rng);
        cout << x << '\n';
    }
}
