#include <iostream>
#include <random>
#include <string>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    string alpha = "abcdeABCDEfghijFGHIJ0123456789   .,!_-";
    int n = uniform_int_distribution<int>(1, 30)(rng);
    for (int i = 0; i < n; i++) cout << alpha[uniform_int_distribution<int>(0, (int)alpha.size() - 1)(rng)];
    cout << '\n';
}
