// LNG-05.04 Check: fills bus after bus; long queues board in blocks first.
#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, s; cin >> n >> s;
    long long buses = 0;
    if (n / s > 1'000'000) { buses = n / s - 1; n -= buses * s; }
    while (n > 0) { n -= s; buses++; }
    cout << buses << " " << -n << "\n";
}
