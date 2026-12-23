#include <iostream>
using namespace std;
int main() {
    long long n, m, s = 0;
    cin >> n >> m;
    for (long long i = 1; i <= n && i <= m; ++i) s += (n / i) * (m / i);
    cout << s << "\n";
}
