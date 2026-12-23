#include <bits/stdc++.h>
using namespace std;
// Ribbons 4.5, 7.2 and 3.1 metres, five equal pieces wanted: the first rounds of the real-number search.
int main() {
    vector<double> r = {4.5, 7.2, 3.1};
    double lo = 0, hi = 8.2, M = 5;
    cout << "| round | lo | hi | mid | pieces at mid | at least 5? | what changes |\n|---:|---:|---:|---:|---|:---:|---|\n";
    cout << fixed << setprecision(4);
    for (int round = 1; round <= 10; ++round) {
        double mid = (lo + hi) / 2, total = 0;
        string parts;
        for (double v : r) { int c = (int)floor(v / mid); total += c; parts += (parts.empty() ? "" : " + ") + to_string(c); }
        bool ok = total >= M;
        cout << "| " << round << " | " << lo << " | " << hi << " | " << mid << " | " << parts << " = " << (int)total << " | " << (ok ? "yes" : "no") << " | " << (ok ? "lo = " : "hi = ") << mid << " |\n";
        (ok ? lo : hi) = mid;
    }
    for (int round = 11; round <= 60; ++round) { double mid = (lo + hi) / 2, total = 0; for (double v : r) total += floor(v / mid); (total >= M ? lo : hi) = mid; }
    cout << "\nAfter 60 rounds the answer is " << setprecision(6) << lo << " metres (exactly 2.4, from 7.2 cut into three).\n";
}
