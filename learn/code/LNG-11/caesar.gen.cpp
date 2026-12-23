#include <iostream>
#include <random>
#include <string>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    int k = uniform_int_distribution<int>(-100, 100)(rng);
    int n = uniform_int_distribution<int>(1, 20)(rng);
    string alpha = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_!?";
    cout << k << '\n';
    for (int i = 0; i < n; i++) cout << alpha[uniform_int_distribution<int>(0, (int)alpha.size() - 1)(rng)];
    cout << '\n';
}
