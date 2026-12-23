#include <iostream>
#include <random>
#include <string>
#include <vector>
using namespace std;

int main(int argc, char** argv) {
    unsigned seed = argc > 1 ? (unsigned)stoul(argv[1]) : 42u;
    mt19937 rng(seed);
    int H = uniform_int_distribution<int>(1, 10)(rng);
    int W = uniform_int_distribution<int>(1, 10)(rng);
    vector<string> g(H, string(W, '.'));
    for (int r = 0; r < H; ++r)
        for (int c = 0; c < W; ++c)
            if (uniform_int_distribution<int>(0, 99)(rng) < 25) g[r][c] = '#';
    int sr = uniform_int_distribution<int>(0, H - 1)(rng);
    int sc = uniform_int_distribution<int>(0, W - 1)(rng);
    g[sr][sc] = '.';
    int len = uniform_int_distribution<int>(1, 40)(rng);
    const string alpha = "FRL";
    string cmds;
    for (int i = 0; i < len; ++i) cmds += alpha[uniform_int_distribution<int>(0, 2)(rng)];
    cout << H << ' ' << W << ' ' << sr << ' ' << sc << '\n';
    for (const string& row : g) cout << row << '\n';
    cout << cmds << '\n';
    return 0;
}
