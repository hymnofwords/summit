// LNG-02.02 Timing program: reads n numbers and prints the running total after each one.
// Usage: rw plain|fast|stdio newline|endl < big.in > out.txt
//   plain = cin/cout as they start, fast = after the fast I/O line, stdio = scanf/printf
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    string mode = argc > 1 ? argv[1] : "plain";
    bool useEndl = argc > 2 && string(argv[2]) == "endl";
    if (mode == "stdio") {
        int n;
        if (scanf("%d", &n) != 1) return 1;
        long long total = 0;
        for (int i = 0; i < n; i++) {
            int x;
            if (scanf("%d", &x) != 1) return 1;
            total += x;
            printf("%lld\n", total);
            if (useEndl) fflush(stdout);
        }
        return 0;
    }
    if (mode == "fast") {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
    }
    int n;
    cin >> n;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;
        total += x;
        if (useEndl) cout << total << endl;
        else cout << total << '\n';
    }
}
