#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    long long maxS = uniform_int_distribution<long long>(0, 20)(rng);
    long long s = uniform_int_distribution<long long>(0, maxS)(rng);
    long long hull = uniform_int_distribution<long long>(1, 25)(rng);
    long long regen = uniform_int_distribution<long long>(0, 10)(rng);
    int ticks = uniform_int_distribution<int>(0, 15)(rng);
    cout << hull << " " << s << " " << maxS << " " << regen << " " << ticks << "\n";
    for (int i = 0; i < ticks; i++) {
        if (i) cout << " ";
        cout << uniform_int_distribution<long long>(0, 15)(rng);
    }
    cout << "\n";
}
