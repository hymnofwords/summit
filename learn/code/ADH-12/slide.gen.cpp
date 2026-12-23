#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int shapes[][2] = {{2, 2}, {2, 3}, {3, 2}, {2, 4}};
    int s = R(0, 3), n = shapes[s][0], m = shapes[s][1];
    vector<int> b(n * m);
    iota(b.begin(), b.end(), 0);
    shuffle(b.begin(), b.end(), rng);
    cout << n << " " << m << "\n";
    for (int x : b) cout << x << " ";
    cout << "\n";
}
