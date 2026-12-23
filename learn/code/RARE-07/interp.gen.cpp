#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int m = R(1, 9);
    set<int> xs;
    while ((int)xs.size() < m) xs.insert(R(0, 50));
    cout << m << " " << R(0, 100) << "\n";
    for (int x : xs) cout << x << " " << R(0, 1000) << "\n";
}
