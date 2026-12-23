#include <bits/stdc++.h>
using namespace std;

// The inner loop runs i times, and i takes the values n, n/2, n/4, ... down to 1.
// So the total is n + n/2 + n/4 + ... (rounded down each time). That is about 60 additions, not n steps.
long long loopCount(long long n) {
    long long total = 0;
    for (long long i = n; i >= 1; i /= 2) total += i;
    return total;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long n;
        cin >> n;
        cout << loopCount(n) << "\n";
    }
}
