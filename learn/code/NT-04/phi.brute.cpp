#include <iostream>
#include <numeric>
using namespace std;
int main() {
    int n;
    cin >> n;
    long long sum = 0, last = 0;
    for (int v = 1; v <= n; ++v) {
        long long c = 0;
        for (int k = 1; k <= v; ++k) c += gcd(k, v) == 1;
        sum += c; last = c;
    }
    cout << last << ' ' << sum << "\n";
}
