#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 5), avg = R(0, 4);
    vector<int> a(n, avg);
    for (int k = R(0, 12); k > 0; --k) {
        int i = R(0, n - 1), j = R(0, n - 1);
        if (a[i] > 0) --a[i], ++a[j];
    }
    cout << n << "\n";
    for (int x : a) cout << x << " ";
    cout << "\n";
}
