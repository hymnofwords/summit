#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = uniform_int_distribution<int>(2, 40)(rng);
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        if (i) cout << " ";
        cout << uniform_int_distribution<int>(0, 1439)(rng);
    }
    cout << "\n";
}
