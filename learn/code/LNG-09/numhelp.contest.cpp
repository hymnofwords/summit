#include <iostream>
#include <numeric>
using namespace std;

// [region helpers]
int digitSum(long long x) {
    unsigned long long m = x < 0 ? 0ULL - (unsigned long long)x : (unsigned long long)x;
    int s = 0;
    for (; m > 0; m /= 10) s += (int)(m % 10);
    return s;
}
// [endregion]

int main() {
    int q;
    cin >> q;
    while (q--) {
        long long a, b; cin >> a >> b;
        cout << digitSum(a) << ' ' << digitSum(b) << ' ' << std::gcd(a, b) << '\n';
    }
}
