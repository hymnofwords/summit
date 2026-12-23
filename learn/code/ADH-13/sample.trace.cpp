// How often do k random probes all miss, when exactly a quarter of 1000 items are good?
#include <bits/stdc++.h>
using namespace std;
int main() {
    mt19937 rng(5);
    cout << "| probes k | chance all miss, (3/4)^k | misses in 100000 trials |\n|---|---|---|\n";
    for (int k : {1, 5, 10, 20, 40}) {
        int missed = 0;
        for (int t = 0; t < 100000; ++t) {
            bool hit = false;
            for (int j = 0; j < k && !hit; ++j) hit = rng() % 1000 < 250;
            missed += !hit;
        }
        cout << "| " << k << " | " << scientific << setprecision(1) << pow(0.75, k) << " | " << missed << " |\n";
    }
    cout << "\nA fixed probing order can be forced to make " << 1000 - 250 + 1 << " probes.\n";
}
