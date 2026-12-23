#include <iostream>
#include <random>
#include <string>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    string alpha = "abc";
    int n = uniform_int_distribution<int>(1, 20)(rng);
    int m = uniform_int_distribution<int>(1, 4)(rng);
    for (int i = 0; i < n; i++) cout << alpha[uniform_int_distribution<int>(0, 2)(rng)];
    cout << '\n';
    for (int i = 0; i < m; i++) cout << alpha[uniform_int_distribution<int>(0, 2)(rng)];
    cout << '\n';
}
