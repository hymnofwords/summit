#include <bits/stdc++.h>
using namespace std;

long long deep(int n) {
    volatile char pad[48];                 // keeps a real stack frame, so the compiler cannot flatten the calls
    pad[0] = (char)n;
    if (n == 0) return 0;
    return deep(n - 1) + (pad[0] & 1);
}

int main() {
    int n;
    cin >> n;
    cout << "depth " << n << endl;
    cout << "result " << deep(n) << endl;
}
