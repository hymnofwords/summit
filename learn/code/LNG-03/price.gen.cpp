#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoul(argv[1]));
    int n = 1 + int(rng() % 5);
    for (int i = 0; i < n; i++) {
        unsigned long long top = rng() % 3 == 0 ? 1000000000000000000ULL : rng() % 2 ? 1000ULL : 20ULL;
        cout << rng() % (top + 1) << "\n";
    }
}
