#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| guests n | handshakes n(n-1)/2 | change from the row above |\n|---:|---:|---:|\n";
    long long prev = 0;
    for (int n : {2, 3, 4, 5, 6, 12, 24, 48, 96}) {
        long long pairs = 0;
        for (int i = 1; i <= n; ++i) for (int j = i + 1; j <= n; ++j) ++pairs;
        cout << "| " << n << " | " << pairs << " | ";
        if (prev == 0 || (n != 12 && n != 24 && n != 48 && n != 96)) cout << (prev ? "+" + to_string(pairs - prev) : string("")) << " |\n";
        else cout << "x" << fixed << setprecision(2) << (double)pairs / prev << " |\n";
        prev = pairs;
        if (n == 6) prev = pairs;
    }
}
