// LNG-03.06 Timing program: reads n numbers and prints only their sum (reading is almost all the work).
// Usage: readsum plain|fast|stdio|getchar < nums.in
//   plain = cin as it starts, fast = after the fast I/O line, stdio = scanf, getchar = a hand-written reader
#include <bits/stdc++.h>
using namespace std;

// [region reader]
// readInt(): reads the next whole number (it may start with '-') one character at a time.
// Needs: the input really contains a number next; no error checking.
int readInt() {
    int c = getchar();
    while (c == ' ' || c == '\n' || c == '\r') c = getchar();   // skip spaces and line ends
    bool negative = false;
    if (c == '-') {
        negative = true;
        c = getchar();
    }
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');   // add one more digit at the right
        c = getchar();
    }
    return negative ? -x : x;
}
// [endregion]

int main(int argc, char** argv) {
    string mode = argc > 1 ? argv[1] : "plain";
    int n = 0;
    long long sum = 0;
    if (mode == "stdio") {
        if (scanf("%d", &n) != 1) return 1;
        for (int i = 0; i < n; i++) {
            int x;
            if (scanf("%d", &x) != 1) return 1;
            sum += x;
        }
    } else if (mode == "getchar") {
        n = readInt();
        for (int i = 0; i < n; i++) sum += readInt();
    } else {
        if (mode == "fast") {
            ios::sync_with_stdio(false);
            cin.tie(nullptr);
        }
        cin >> n;
        for (int i = 0; i < n; i++) {
            int x;
            cin >> x;
            sum += x;
        }
    }
    printf("%lld\n", sum);
}
