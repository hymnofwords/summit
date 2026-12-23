// demo: forgets x < 2 AND uses d < x / d (misses prime squares like 9 and 25!)
#include <iostream>
using namespace std;

// [region bug]
bool badIsPrime(long long x) {
    for (long long d = 2; d * d < x; d++) {
        if (x % d == 0) return false;
    }
    return true;
}
// [endregion]

int main() {
    for (long long x : {0LL, 1LL, 2LL, 4LL, 9LL, 25LL}) {
        cout << x << ':' << (badIsPrime(x) ? "YES" : "NO") << ' ';
    }
    cout << '\n';
}
