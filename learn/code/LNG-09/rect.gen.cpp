#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    uniform_int_distribution<long long> d(-5, 100000);
    cout << d(rng) << ' ' << d(rng) << '\n';
}
