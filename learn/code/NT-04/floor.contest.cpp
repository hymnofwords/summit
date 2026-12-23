#include <iostream>
#include <algorithm>
using namespace std;
int main() {
    long long n, m;
    cin >> n >> m;
    // [region snippet]
    long long s = 0;
    for (long long l = 1, r; l <= min(n, m); l = r + 1) {
        r = min(n / (n / l), m / (m / l));
        s += (r - l + 1) * (n / l) * (m / l);
    }
    // [endregion]
    cout << s << "\n";
}
