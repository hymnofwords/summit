#include <bits/stdc++.h>
using namespace std;
int main() {
    long long ax, ay, bx, by, cx, cy;
    cin >> ax >> ay >> bx >> by >> cx >> cy;
    // the expanded three-point determinant, in 128 bits
    __int128 d = (__int128)ax * (by - cy) + (__int128)bx * (cy - ay) + (__int128)cx * (ay - by);
    cout << (d > 0 ? 1 : d < 0 ? -1 : 0) << "\n";
}
