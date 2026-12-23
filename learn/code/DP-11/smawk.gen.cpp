#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(1, 9), m = R(1, 9);
    vector<int> x(n), y(m);
    for (int& v : x) v = R(0, 25);
    for (int& v : y) v = R(0, 25);
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());
    cout << n << " " << m << "\n";
    for (int v : x) cout << v << " ";
    for (int v : y) cout << v << " ";
    cout << "\n";
}
