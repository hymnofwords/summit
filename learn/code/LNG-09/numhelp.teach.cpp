#include <iostream>
using namespace std;

// [region helpers]
int digitSum(long long x) {
    unsigned long long mag = (x < 0) ? (0ULL - (unsigned long long)x) : (unsigned long long)x;
    int s = 0;
    while (mag > 0) {
        s += (int)(mag % 10);
        mag /= 10;
    }
    return s;
}

long long myGcd(long long a, long long b) {
    unsigned long long ua = (a < 0) ? (0ULL - (unsigned long long)a) : (unsigned long long)a;
    unsigned long long ub = (b < 0) ? (0ULL - (unsigned long long)b) : (unsigned long long)b;
    while (ub != 0) {
        unsigned long long r = ua % ub;
        ua = ub;
        ub = r;
    }
    return (long long)ua;
}
// [endregion]

int main() {
    int q;
    cin >> q;
    while (q--) {
        long long a, b;
        cin >> a >> b;
        cout << digitSum(a) << ' ' << digitSum(b) << ' ' << myGcd(a, b) << '\n';
    }
}
