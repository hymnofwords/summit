#include <iostream>
using namespace std;

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long a, m;
        cin >> a >> m;
        long long r = a, q = 0;
        while (r < 0) { r += m; --q; }
        while (r >= m) { r -= m; ++q; }
        long long mag = a < 0 ? -a : a, tq = 0;
        while (mag >= m) { mag -= m; ++tq; }
        long long tr = mag;
        if (a < 0) { tq = -tq; tr = -tr; }
        cout << q << " " << r << " " << tq << " " << tr << "\n";
    }
    return 0;
}
