// Check: day by day for short jobs. For long jobs a root in long double, then single days up or down with exact sums.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int t; cin >> t;
    while (t--) {
        long long a, d, goal; cin >> a >> d >> goal;
        long long sum = 0, day = 0, today = a;
        while (sum < goal && day < 200'000) { sum += today; today += d; day++; }
        if (sum >= goal) { cout << day << "\n"; continue; }
        if (d == 0) { cout << goal / a + (goal % a != 0) << "\n"; continue; }
        long double b = a - d / 2.0L;
        long long n = (long long)((-b + sqrtl(b * b + 2.0L * d * goal)) / d);
        auto total = [&](long long k) { return (__int128)k * a + (__int128)k * (k - 1) / 2 * d; };
        while (total(n) >= goal) n--;
        while (total(n) < goal) n++;
        cout << n << "\n";
    }
}
