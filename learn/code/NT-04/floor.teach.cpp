// Input: n m. Output: the sum over i = 1..min(n, m) of floor(n/i) * floor(m/i).
#include <iostream>
#include <algorithm>
using namespace std;
// [region solve]
long long pairedSum(long long n, long long m) {
    long long total = 0;
    long long limit = min(n, m);
    for (long long l = 1, r; l <= limit; l = r + 1) {
        long long qn = n / l, qm = m / l;
        r = min(n / qn, m / qm);          // last i where BOTH quotients are unchanged
        total += (r - l + 1) * qn * qm;
    }
    return total;
}
// [endregion]
int main() {
    long long n, m;
    cin >> n >> m;
    cout << pairedSum(n, m) << "\n";
}
