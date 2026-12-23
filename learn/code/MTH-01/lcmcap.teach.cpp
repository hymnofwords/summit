#include <iostream>
#include <numeric>
using namespace std;

// lcm(a, b), or -1 when it would exceed limit
long long lcmCapped(long long a, long long b, long long limit) {
    long long g = gcd(a, b);
    long long step = a / g;
    if (step > limit / b) return -1;
    return step * b;
}

int main() {
    int t;
    if (!(cin >> t)) return 0;
    const long long LIM = 1000000000000000000LL;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        long long l = lcmCapped(a, b, LIM);
        if (l < 0) cout << "TOOBIG\n";
        else cout << l << "\n";
    }
    return 0;
}
