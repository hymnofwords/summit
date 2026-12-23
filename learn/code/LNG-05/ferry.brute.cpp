// LNG-05.04 Check: looks at every minute; with large k jumps to the multiples near t.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long t, k; cin >> t >> k;
    long long x = t;
    if (k <= 1'000'000) while (x % k != 0) x++;
    else { x = t / k * k; if (x < t) x += k; }
    cout << x << " " << x - t << "\n";
}
