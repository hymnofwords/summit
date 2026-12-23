#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int t = uniform_int_distribution<int>(1, 30)(rng);
    cout << t << "\n";
    for (int i = 0; i < t; ++i)
        cout << uniform_int_distribution<int>(-3000, 3000)(rng) << (i + 1 < t ? ' ' : '\n');
    return 0;
}
