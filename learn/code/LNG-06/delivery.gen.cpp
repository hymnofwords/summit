// LNG-06 inputs for delivery: totals near 3000 and 5000 and anywhere up to 10^7, all four flag pairs.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int near[] = {3000, 5000};
    int t = rng() % 2 ? near[rng() % 2] + (int)(rng() % 3) - 1 : (int)(rng() % (rng() % 2 ? 8000 : 10000001));
    cout << t << " " << rng() % 2 << " " << rng() % 2 << "\n";
}
