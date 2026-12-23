#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = uniform_int_distribution<int>(1, 35)(rng);
    long long target = uniform_int_distribution<long long>(-10, 10)(rng);
    cout << n << " " << target << "\n";
    for (int i = 0; i < n; i++) {
        if (i) cout << " ";
        cout << uniform_int_distribution<long long>(-10, 10)(rng);
    }
    cout << "\n";
}
