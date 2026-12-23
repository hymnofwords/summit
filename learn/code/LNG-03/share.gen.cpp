#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int t = 1 + int(rng() % 4);
    unsigned big = rng() % 3 == 0 ? 1000000u : 100u;
    cout << t << "\n";
    while (t--) cout << rng() % (big + 1) << " " << 1 + rng() % big << "\n";
}
