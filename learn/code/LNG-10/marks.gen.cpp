#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 8;
    cout << n << "\n";
    for (int s = 0; s < n; s++) {
        int k = rng() % 6;
        cout << k;
        for (int j = 0; j < k; j++) cout << ' ' << rng() % 101;
        cout << "\n";
    }
}
