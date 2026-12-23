#include <bits/stdc++.h>
using namespace std;
int main() {
    long long x, y, cx, cy;
    int k;
    cin >> x >> y >> cx >> cy >> k;
    x -= cx; y -= cy;
    for (int i = 0; i < ((k % 4) + 4) % 4; ++i) { long long t = x; x = -y; y = t; }
    cout << x + cx << " " << y + cy << "\n";
}
