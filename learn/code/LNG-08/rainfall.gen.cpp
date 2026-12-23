#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = uniform_int_distribution<int>(1, 30)(rng);
    int k = uniform_int_distribution<int>(1, n)(rng);
    cout << n << " " << k << "\n";
    for (int i = 0; i < n; i++) {
        if (i) cout << " ";
        cout << uniform_int_distribution<long long>(0, 100)(rng);
    }
    cout << "\n";
}
