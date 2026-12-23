#include <bits/stdc++.h>
using namespace std;
typedef __int128 big;
int main() {
    int q; cin >> q;
    while (q--) {
        string name; long long L;
        cin >> name >> L;
        if (name == "n") { cout << L << "\n"; continue; }      // n <= L is the whole condition
        long long n = 0;
        while (true) {
            long long m = n + 1;
            big steps;
            if (name == "nlogn") { int bits = 0; for (long long t = m; t > 0; t >>= 1) ++bits; steps = (big)m * bits; }
            else if (name == "n2") steps = (big)m * m;
            else if (name == "n3") steps = (big)m * m * m;
            else if (name == "2^n") { steps = 1; for (long long i = 0; i < m; ++i) steps *= 2; }
            else { steps = 1; for (long long i = 2; i <= m; ++i) steps *= i; }
            if (steps > L) break;
            n = m;
        }
        cout << n << "\n";
    }
}
