// LNG-04 Short pieces of code quoted in the text.
#include <bits/stdc++.h>
using namespace std;

int main() {
    {
        // [region box]
        int left = 4;      // makes a box: type, name, first value
        left = 9;          // fills the box again: no type this time
        // [endregion]
        cout << left << "\n";
    }
    {
        // [region alias]
        using ll = long long;        // new way
        typedef long long LL;        // the same in the older way
        // [endregion]
        cout << sizeof(ll) + sizeof(LL) << "\n";
    }
    {
        // [region seconds]
        int s = 7384;
        cout << s / 3600 << " " << s % 3600 / 60 << " " << s % 60;   // 2 3 4
        // [endregion]
        cout << "\n";
    }
    {
        // [region share]
        int n = 23, k = 6;
        for (int i = 0; i < k; i++) cout << n / k + (i < n % k ? 1 : 0) << " ";   // 4 4 4 4 4 3
        // [endregion]
        cout << "\n";
    }
    {
        double a = 0.1 + 0.2, b = 0.3;
        // [region close]
        if (abs(a - b) < 1e-9) cout << "equal\n";
        // [endregion]
    }
    {
        // [region fresh]
        for (int i = 0; i <= 10; i++) {
            double x = i / 10.0;       // 0, 0.1, 0.2 and so on, with one rounding each
            cout << x << " ";
        }
        // [endregion]
        cout << "\n";
    }
    {
        // [region read]
        string s;
        cin >> s;
        __int128 x = 0;
        for (char c : s) x = x * 10 + (c - '0');   // for numbers without a minus
        // [endregion]
        cout << (long long)(x / 1'000'000'000'000'000'000) << "\n";
    }
    {
        long long m1 = 999'999'999'999'999'998, s1 = 999'999'999'999'999'999, m2 = 999'999'999'999'999'999, s2 = 1'000'000'000'000'000'000;
        // [region less]
        bool less = (__int128)m1 * s2 < (__int128)m2 * s1;
        // [endregion]
        cout << less << (double(m1) / double(s1) < double(m2) / double(s2)) << "\n";
    }
}
