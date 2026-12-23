// LNG-03.02 Timing program: prints the numbers 1..N, one per line, after the fast I/O line.
// Usage: lines N newline|endl > out.txt
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n = argc > 1 ? atoi(argv[1]) : 10;
    bool useEndl = argc > 2 && string(argv[2]) == "endl";
    for (int i = 1; i <= n; i++) {
        if (useEndl) cout << i << endl;
        else cout << i << '\n';
    }
}
