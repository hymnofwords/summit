// LNG-05.04 Check: walks along the street; long streets from multiple to multiple or in blocks of k.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, r, k; cin >> l >> r >> k;
    long long c = 0;
    while (r - l + 1 >= k && (r - l + 1) / k > 1'000'000) { long long b = (r - l + 1) / k; c += b; l += b * k; }
    if (r - l <= 1'000'000) { for (long long x = l; x <= r; x++) c += x % k == 0; }
    else { long long x = l; if (x % k != 0) x += k - x % k; for (; x <= r; x += k) c++; }
    cout << c << "\n";
}
