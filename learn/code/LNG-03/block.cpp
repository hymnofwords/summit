// LNG-03.06 Timing program for the fread reader: prints the sum of n numbers.
#include <bits/stdc++.h>
using namespace std;
char buf[1 << 16];
size_t have = 0, at = 0;
int next_char() {
    if (at == have) { have = fread(buf, 1, sizeof buf, stdin); at = 0; if (have == 0) return EOF; }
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
int main() {
    int n = next_int(); long long sum = 0;
    for (int i = 0; i < n; i++) sum += next_int();
    printf("%lld\n", sum);
}
