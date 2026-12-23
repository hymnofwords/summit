#include <iostream>
using namespace std;

// Read n values and print the six requested summaries.
void report(int n) {
    long long sum = 0;
    int cnt = 0, lo = 0, hi = 0;
    bool zero = false;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        sum += x;
        cnt += (x >= 0 && x <= 10);
        if (x == 0) zero = true;
        if (!i || x < lo) lo = x;
        if (!i || x > hi) hi = x;
    }
    cout << cnt << ' ' << sum << ' ';
    if (n) cout << lo << ' ' << hi;
    else cout << "EMPTY";
    cout << ' ' << zero << ' ' << (cnt == n) << '\n';
}

int main() {
    int n;
    cin >> n;
    report(n);
}
