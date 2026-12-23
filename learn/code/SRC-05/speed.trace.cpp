#include <bits/stdc++.h>
using namespace std;
// Piles 5, 8, 3, 10 and 7 hours: the two-marker search for the slowest speed that finishes in time.
int main() {
    vector<long long> p = {5, 8, 3, 10};
    long long H = 7, lo = 0, hi = 10;
    cout << "| step | lo (too slow) | hi (fast enough) | mid | hours at mid | within 7 hours? | what changes |\n|---:|---:|---:|---:|---|:---:|---|\n";
    for (int step = 1; hi - lo > 1; ++step) {
        long long mid = lo + (hi - lo) / 2, total = 0;
        string parts;
        for (long long v : p) { long long h = (v + mid - 1) / mid; total += h; parts += (parts.empty() ? "" : " + ") + to_string(h); }
        bool ok = total <= H;
        cout << "| " << step << " | " << lo << " | " << hi << " | " << mid << " | " << parts << " = " << total << " | " << (ok ? "yes" : "no") << " | " << (ok ? "hi = " : "lo = ") << mid << " |\n";
        (ok ? hi : lo) = mid;
    }
    cout << "\nThe markers are now neighbours (lo = " << lo << ", hi = " << hi << "), so the answer is " << hi << ".\n";
}
