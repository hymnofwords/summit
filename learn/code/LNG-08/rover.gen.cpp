#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int L = uniform_int_distribution<int>(1, 15)(rng);
    int start = uniform_int_distribution<int>(0, L)(rng);
    int maxFuel = uniform_int_distribution<int>(0, 10)(rng);
    int m = uniform_int_distribution<int>(0, 30)(rng);
    cout << L << " " << start << " " << maxFuel << " " << m << "\n";
    const char* cmds = "MMMTCC";
    for (int i = 0; i < m; i++) {
        if (i) cout << " ";
        cout << cmds[uniform_int_distribution<int>(0, 5)(rng)];
    }
    cout << "\n";
}
