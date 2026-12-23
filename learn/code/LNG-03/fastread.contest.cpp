// LNG-03.06 A reader that fetches 65,536 characters at a time with fread.
#include <bits/stdc++.h>
using namespace std;

// [region block]
// Usage: int x = next_int();   Needs: a whole number comes next and fits in an int.
char buf[1 << 16];                       // the basket: room for 65536 characters
size_t have = 0, at = 0;                 // how many it holds, and the next one to use

int next_char() {
    if (at == have) {                    // basket empty: one trip to the input
        have = fread(buf, 1, sizeof buf, stdin);
        at = 0;
        if (have == 0) return EOF;
    }
    return (unsigned char)buf[at++];
}

int next_int() {
    int c = next_char();
    while (c != '-' && (c < '0' || c > '9')) c = next_char();
    bool neg = c == '-';
    if (neg) c = next_char();
    int x = 0;
    for (; c >= '0' && c <= '9'; c = next_char()) x = x * 10 + (c - '0');
    return neg ? -x : x;
}
// [endregion]

int main() {
    int n = next_int(), hi = INT_MIN;
    long long sum = 0;
    for (int i = 0; i < n; i++) {
        int x = next_int();
        sum += x;
        hi = max(hi, x);
    }
    printf("%lld %d\n", sum, hi);
}
