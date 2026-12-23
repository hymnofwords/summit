#include <iostream>
#include <random>
#include <string>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 1);
    string alpha = "abc";
    int n = uniform_int_distribution<int>(1, 15)(rng);
    bool makePal = uniform_int_distribution<int>(0, 1)(rng);
    string s(n, 'a');
    for (int i = 0; i < (makePal ? (n + 1) / 2 : n); i++) {
        char c = alpha[uniform_int_distribution<int>(0, 2)(rng)];
        s[i] = c;
        if (makePal) s[n - 1 - i] = c;
    }
    cout << s << '\n';
}
