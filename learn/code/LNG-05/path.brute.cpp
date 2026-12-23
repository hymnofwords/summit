// LNG-05.01 Check: counts squares one by one; large gardens ring by ring in one sum.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long w, h, d; cin >> w >> h >> d;
    long long s = 0;
    if (w <= 300 && h <= 300 && d <= 100) {
        for (long long x = -d; x < w + d; x++)
            for (long long y = -d; y < h + d; y++) s += x < 0 || x >= w || y < 0 || y >= h;
    } else {
        for (long long k = 1; k <= d && d <= 1'000'000; k++) s += 2 * (w + 2 * k - 2) + 2 * (h + 2 * k - 2) + 4;
        if (d > 1'000'000) s = (long long)((__int128)4 * d * d + (__int128)2 * d * w + (__int128)2 * d * h);
    }
    cout << s << "\n";
}
