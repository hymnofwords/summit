#include <iostream>
using namespace std;

int main() {
    long long n, k;
    if (!(cin >> n >> k)) return 0;
    long long s = n * (n + 1) / 2;
    long long sq = n * (n + 1) * (2 * n + 1) / 6;
    long long oddCount = (n + 1) / 2;
    long long odds = oddCount * oddCount;
    long long cnt = n / k;
    long long mult = k * (cnt * (cnt + 1) / 2);
    int m = (int)(n % 40) + 1;
    long long pow2 = (1LL << m) - 1;
    cout << s << " " << sq << " " << odds << " " << cnt << " " << mult << " " << pow2 << "\n";
    return 0;
}
