#include <bits/stdc++.h>
using namespace std;
static string sci(long double x) { if (!(x < 1e300L)) return "huge"; char b[40]; snprintf(b, sizeof b, "%.1Le", x); return b; }
static string time_text(long double steps) {                 // steps at 10^8 per second
    if (!(steps < 1e300L)) return "huge";
    long double s = steps / 1e8L;
    char b[60];
    if (s < 1e-3L) snprintf(b, sizeof b, "%.0Lf us", s * 1e6L);
    else if (s < 1) snprintf(b, sizeof b, "%.0Lf ms", s * 1e3L);
    else if (s < 120) snprintf(b, sizeof b, "%.1Lf s", s);
    else if (s < 7200) snprintf(b, sizeof b, "%.0Lf min", s / 60);
    else if (s < 172800) snprintf(b, sizeof b, "%.0Lf hours", s / 3600);
    else if (s < 3.15e7L * 2) snprintf(b, sizeof b, "%.0Lf days", s / 86400);
    else if (s / 3.15e7L < 1e6L) snprintf(b, sizeof b, "%.0Lf years", s / 3.15e7L);
    else snprintf(b, sizeof b, "%.0Le years", s / 3.15e7L);
    return b;
}
int main() {
    vector<long long> ns = {10, 20, 50, 100, 1000, 100000, 1000000};
    cout << "Steps (rounded to one digit and a power of ten)\n\n";
    cout << setw(9) << "n" << setw(11) << "log n" << setw(11) << "sqrt n" << setw(11) << "n" << setw(11) << "n log n" << setw(11) << "n^2" << setw(11) << "n^3" << setw(11) << "2^n" << setw(12) << "n!" << "\n";
    for (long long n : ns) {
        long double x = n;
        cout << setw(9) << n << setw(11) << sci(log2l(x)) << setw(11) << sci(sqrtl(x)) << setw(11) << sci(x) << setw(11) << sci(x * log2l(x)) << setw(11) << sci(x * x) << setw(11) << sci(x * x * x) << setw(11) << sci(powl(2, x)) << setw(12) << sci(tgammal(x + 1)) << "\n";
    }
    cout << "\nTime at 10^8 steps per second\n\n";
    cout << setw(9) << "n" << setw(11) << "n" << setw(11) << "n log n" << setw(11) << "n^2" << setw(11) << "n^3" << setw(15) << "2^n" << setw(15) << "n!" << "\n";
    for (long long n : ns) {
        long double x = n;
        cout << setw(9) << n << setw(11) << time_text(x) << setw(11) << time_text(x * log2l(x)) << setw(11) << time_text(x * x) << setw(11) << time_text(x * x * x) << setw(15) << time_text(powl(2, x)) << setw(15) << time_text(tgammal(x + 1)) << "\n";
    }
}
