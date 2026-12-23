#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 10), m = R(1, 10), w = R(0, 4);
    cout << n << " " << m << "\n";
    vector<int> col(m), acc(m, 0);
    for (int& x : col) x = R(-20, 20);
    for (int i = 0; i < n; ++i) {
        int row = R(-20, 20), run = 0;
        for (int j = 0; j < m; ++j) {
            run += R(0, w) == 0 ? 0 : R(0, w);
            acc[j] += run;
            cout << row + col[j] - acc[j] << " ";
        }
        cout << "\n";
    }
}
