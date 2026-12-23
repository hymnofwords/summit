#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    int q = uniform_int_distribution<int>(1, 10)(rng);
    cout << q << '\n';
    for (int i = 0; i < q; i++) {
        int k = uniform_int_distribution<int>(1, 2)(rng);
        if (k == 1) cout << "1 " << uniform_int_distribution<long long>(-3, 100000)(rng) << '\n';
        else cout << "2 " << uniform_int_distribution<long long>(-3, 100000)(rng) << ' ' << uniform_int_distribution<long long>(-3, 100000)(rng) << '\n';
    }
}
