#include <bits/stdc++.h>
using namespace std;
// Steps to visit every set bit of random 64-bit masks with k set bits: the clearing loop does k steps, a scan over all positions does 64.
int main() {
    mt19937_64 rng(12345);
    printf("| ones in the mask | steps with x &= x - 1 | steps scanning all 64 positions |\n|---:|---:|---:|\n");
    for (int k : {1, 3, 8, 32, 64}) {
        long long steps = 0; int trials = 1000;
        for (int t = 0; t < trials; ++t) {
            unsigned long long x = 0;
            vector<int> pos(64); iota(pos.begin(), pos.end(), 0); shuffle(pos.begin(), pos.end(), rng);
            for (int i = 0; i < k; ++i) x |= 1ULL << pos[i];
            while (x) { x &= x - 1; ++steps; }
        }
        printf("| %d | %lld | 64 |\n", k, steps / trials);
    }
}
