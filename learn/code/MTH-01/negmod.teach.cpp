#include <iostream>
using namespace std;

long long floorMod(long long a, long long m) { return ((a % m) + m) % m; }
long long floorDiv(long long a, long long m) {
    long long q = a / m;
    if (a % m != 0 && ((a < 0) != (m < 0))) --q;
    return q;
}

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long a, m;
        cin >> a >> m;
        cout << floorDiv(a, m) << " " << floorMod(a, m) << " " << a / m << " " << a % m << "\n";
    }
    return 0;
}
