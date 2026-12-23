// LNG-04.07 Example problem E1: after how many days has the shop printed at least `target` pages?
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region pages]
    int t;
    cin >> t;
    while (t--) {
        long long a, d, target;
        cin >> a >> d >> target;
        long long low = 1, high = d == 0 ? target : min(target, 2'000'000'000LL);
        while (low < high) {
            long long n = low + (high - low) / 2;
            __int128 printed = (__int128)n * a + (__int128)n * (n - 1) / 2 * d;
            if (printed >= target) high = n;     // n days are enough, maybe fewer
            else low = n + 1;
        }
        cout << low << "\n";
    }
    // [endregion]
}
