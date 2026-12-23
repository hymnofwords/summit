#include <bits/stdc++.h>
using namespace std;
// [region snippet]
// n people in a circle, every k-th leaves; returns the survivor, numbered from 1
long long josephus(long long n, long long k) {
    if (k == 1) return n;
    if (n == 1) return 1;
    if (k == 2) {                                   // closed form
        long long p = 1;
        while (p * 2 <= n) p *= 2;
        return 2 * (n - p) + 1;
    }
    if (n <= k) {                                   // small n: the plain recurrence
        long long w = 0;
        for (long long size = 2; size <= n; ++size) w = (w + k) % size;
        return w + 1;
    }
    long long w = josephus(n - n / k, k) - 1;       // remove n/k people in one sweep
    w -= n % k;
    if (w < 0) w += n;
    else w += w / (k - 1);
    return w + 1;
}
// [endregion]
int main() {
    long long n, k;
    cin >> n >> k;
    cout << josephus(n, k) << "\n";
}
