#include <algorithm>
#include <iostream>
using namespace std;

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        long long g = 1;
        for (long long d = min(a, b); d >= 1; --d)
            if (a % d == 0 && b % d == 0) { g = d; break; }
        long long hi = max(a, b), lo = min(a, b);
        long long l = hi;
        while (l % lo != 0) l += hi;
        cout << g << " " << l << "\n";
    }
    return 0;
}
