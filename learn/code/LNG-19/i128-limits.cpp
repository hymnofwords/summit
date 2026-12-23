#include <bits/stdc++.h>
using namespace std;
using i128 = __int128;
using u128 = unsigned __int128;
string str(u128 u) { if (!u) return "0"; string s; while (u) { s += char('0' + (int)(u % 10)); u /= 10; } reverse(s.begin(), s.end()); return s; }
int main() {
    u128 maxU = ~(u128)0;
    i128 maxI = (i128)(maxU >> 1);
    cout << "largest long long:          " << LLONG_MAX << " (19 digits)\n";
    cout << "largest unsigned long long: " << ULLONG_MAX << " (20 digits)\n";
    cout << "largest __int128:           " << str((u128)maxI) << " (" << str((u128)maxI).size() << " digits)\n\n";
    long long a = 1000000000000000000LL;
    unsigned long long wrapped = (unsigned long long)a * (unsigned long long)a;
    cout << "10^18 * 10^18 in 64 bits (wraps round):  " << wrapped << "\n";
    cout << "10^18 * 10^18 in __int128:               " << str((u128)a * (u128)a) << "\n\n";
    long long m = 999999999999999989LL, x = 999999999999999000LL, y = 998000000000000000LL;
    long long wrong = (long long)((unsigned long long)x * (unsigned long long)y % (unsigned long long)m);
    long long right = (long long)((i128)x * y % m);
    cout << "x * y mod m with m = 999999999999999989\n";
    cout << "  64-bit product, then mod:  " << wrong << "\n";
    cout << "  __int128 product, then mod: " << right << "\n";
}
