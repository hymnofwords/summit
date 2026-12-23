// LNG-05.08 Example 1: first number minus second number for t pairs, with a small reading function.
#include <bits/stdc++.h>
using namespace std;

// [region gap]
long long read() {
    long long x;
    cin >> x;
    return x;
}

int main() {
    long long t = read();
    while (t--) {
        long long first = read();
        long long second = read();
        cout << first - second << "\n";
    }
}
// [endregion]
