#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 6), kind = R(0, 2);
    cout << n << "\n";
    vector<int> p(n, 0);
    for (int i = 1; i < n; ++i) p[i] = p[i - 1] + R(0, 4);
    for (int j = 0; j < n; ++j)
        for (int i = j; i < n; ++i) {
            int s = p[i] - p[j], v = s * s;
            if (kind == 1 && R(0, 9) == 0) v += R(-2, 2);
            if (kind == 2) v = i == j ? 0 : R(0, 5);
            cout << v << " ";
        }
    cout << "\n";
}
