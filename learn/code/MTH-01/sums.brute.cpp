#include <iostream>
using namespace std;

int main() {
    long long n, k;
    if (!(cin >> n >> k)) return 0;
    long long s = 0, sq = 0, odds = 0, cnt = 0, mult = 0;
    for (long long i = 1; i <= n; ++i) {
        s += i;
        sq += i * i;
        if (i % 2 == 1) odds += i;
        if (i % k == 0) { ++cnt; mult += i; }
    }
    int m = (int)(n % 40) + 1;
    long long p = 0, term = 1;
    for (int i = 0; i < m; ++i) { p += term; term *= 2; }
    cout << s << " " << sq << " " << odds << " " << cnt << " " << mult << " " << p << "\n";
    return 0;
}
