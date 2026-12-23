#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int n = R(0, 14);
    long long top = R(0, 1) ? 20 : 1000000000;
    vector<long long> a(n);
    long long total = 0;
    for (auto& x : a) x = R(0, (int)top), total += x;
    cout << n << " " << (long long)(rng() % (unsigned long long)(total + 2)) << "\n";
    for (auto x : a) cout << x << " ";
    cout << "\n";
}
