#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 5;
    cout << n << '\n';
    for (int i = 0; i < n; ++i) cout << rng() % 4 << ' ';
    cout << '\n';
}
