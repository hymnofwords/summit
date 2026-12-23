#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 12;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << (int)(rng() % 11) - 5 << (i + 1 < n ? ' ' : '\n');
}
