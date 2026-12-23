// LNG-05.03 Check: searches the largest t with t/a + t/b <= 1, compared with 128-bit products.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b; cin >> a >> b;
    long long low = 0, high = min(a, b);
    while (low < high) {
        long long t = low + (high - low + 1) / 2;
        if ((__int128)t * b + (__int128)t * a <= (__int128)a * b) low = t; else high = t - 1;
    }
    cout << low << "\n";
}
