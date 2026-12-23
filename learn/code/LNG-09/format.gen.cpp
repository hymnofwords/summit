#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    int q = uniform_int_distribution<int>(1, 10)(rng);
    cout << q << '\n';
    const char fills[] = {'0', '.', '_', '*'};
    for (int i = 0; i < q; i++) {
        int mode = uniform_int_distribution<int>(1, 3)(rng);
        long long x = uniform_int_distribution<long long>(-99999, 99999)(rng);
        if (mode == 1) cout << "1 " << x << '\n';
        else if (mode == 2) cout << "2 " << x << ' ' << uniform_int_distribution<int>(0, 10)(rng) << '\n';
        else cout << "3 " << x << ' ' << uniform_int_distribution<int>(0, 10)(rng) << ' ' << fills[uniform_int_distribution<int>(0, 3)(rng)] << '\n';
    }
}
