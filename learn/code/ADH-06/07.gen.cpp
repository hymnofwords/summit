#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + rng() % 8;
    cout << n << '\n';
    vector<int> a(n), b(n);
    iota(a.begin(), a.end(), 1);
    shuffle(a.begin(), a.end(), rng);                 // one valid face per card ...
    for (int i = 0; i < n; ++i) b[i] = 1 + rng() % n; // ... and a random back
    if (rng() % 3 == 0) a[rng() % n] = 1 + rng() % n; // sometimes spoil it
    for (int i = 0; i < n; ++i)
        if (rng() % 2) cout << a[i] << ' ' << b[i] << '\n';
        else cout << b[i] << ' ' << a[i] << '\n';
}
