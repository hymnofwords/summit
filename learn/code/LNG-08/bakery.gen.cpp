#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = uniform_int_distribution<int>(1, 20)(rng);
    cout << n << "\n";
    for (int i = 0; i < n; i++) {
        cout << uniform_int_distribution<int>(0, 50)(rng) << " "
             << uniform_int_distribution<int>(0, 50)(rng) << " "
             << uniform_int_distribution<int>(0, 200)(rng) << "\n";
    }
}
