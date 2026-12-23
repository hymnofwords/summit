#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    int n = uniform_int_distribution<int>(1, 8)(rng);
    int q = uniform_int_distribution<int>(0, 15)(rng);
    cout << n << ' ' << q << '\n';
    for (int i = 0; i < n; i++) cout << (i ? " " : "") << uniform_int_distribution<long long>(0, 1000)(rng);
    cout << '\n';
    for (int i = 0; i < q; i++) {
        int u = uniform_int_distribution<int>(0, n - 1)(rng);
        int v = uniform_int_distribution<int>(0, n - 1)(rng);
        long long amt = uniform_int_distribution<long long>(-10, 1200)(rng);
        cout << u << ' ' << v << ' ' << amt << '\n';
    }
}
