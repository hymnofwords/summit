#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = uniform_int_distribution<int>(1, 15)(rng);
    int rounds = uniform_int_distribution<int>(0, 20)(rng);
    cout << n << " " << rounds << "\n";
    for (int i = 0; i < n; i++) {
        if (i) cout << " ";
        cout << uniform_int_distribution<long long>(0, 100)(rng);
    }
    cout << "\n";
}
