#include <bits/stdc++.h>
using namespace std;
// [region snippet]
struct FastReader {
    char buf[1 << 16];
    size_t len = 0, pos = 0;
    int get() {
        if (pos == len) {
            len = fread(buf, 1, sizeof buf, stdin);
            pos = 0;
            if (len == 0) return EOF;
        }
        return buf[pos++];
    }
    bool next(long long& x) {                       // false at end of input
        int c = get();
        while (c != EOF && c != '-' && (c < '0' || c > '9')) c = get();
        if (c == EOF) return false;
        bool neg = c == '-';
        if (neg) c = get();
        for (x = 0; c >= '0' && c <= '9'; c = get()) x = x * 10 + (c - '0');
        if (neg) x = -x;
        return true;
    }
};
// [endregion]
int main() {
    static FastReader in;
    long long x, total = 0, count = 0;
    while (in.next(x)) total += x, ++count;
    cout << count << " " << total << "\n";
}
