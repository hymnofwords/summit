#include <iostream>
#include <numeric>
using namespace std;
int main() {
    int n;
    cin >> n;
    long long s = 0, c = 0;
    for (int k = 1; k <= n; ++k) s += gcd(k, n);
    for (int a = 1; a <= n; ++a)
        for (int b = 1; b <= n; ++b) c += n % a == 0 && n % b == 0 && lcm(a, b) == n;
    cout << s << ' ' << c << "\n";
}
