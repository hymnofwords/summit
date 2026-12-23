#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    auto convex = [&](int len, int w) {
        vector<int> slope(len - 1), v{R(-w, w)};
        for (int& s : slope) s = R(-w, w);
        sort(slope.begin(), slope.end());
        for (int s : slope) v.push_back(v.back() + s);
        return v;
    };
    auto any = [&](int len, int w) {
        vector<int> v(len);
        for (int& x : v) x = R(-w, w);
        return v;
    };
    int w = R(0, 3) ? R(1, 6) : 1000000;
    int n = R(1, 12), m = R(1, 12);
    cout << n << " " << m << "\n";
    for (int x : any(n, w)) cout << x << " ";
    cout << "\n";
    for (int x : convex(m, w)) cout << x << " ";
    cout << "\n";
}
