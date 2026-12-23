#include <iostream>
#include <random>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int H = uniform_int_distribution<int>(1, 10)(rng);
    int W = uniform_int_distribution<int>(1, 10)(rng);
    cout << H << ' ' << W << '\n';
    for (int r = 0; r < H; ++r) {
        for (int c = 0; c < W; ++c)
            cout << char('a' + uniform_int_distribution<int>(0, 25)(rng));
        cout << '\n';
    }
    return 0;
}
