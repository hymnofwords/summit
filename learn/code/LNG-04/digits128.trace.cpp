// LNG-04.07 Trace: how a large number leaves one digit at a time.
#include <bits/stdc++.h>
using namespace std;

int main() {
    __int128 x = (__int128)4096 * 4096;
    cout << "| Round | x before | `x % 10` | `x / 10` | Text so far |\n|---:|---:|---:|---:|---|\n";
    string s;
    for (int round = 1; x != 0; round++) {
        int d = x % 10;
        s += char('0' + d);
        cout << "| " << round << " | " << (long long)x << " | " << d << " | " << (long long)(x / 10) << " | `" << s << "` |\n";
        x /= 10;
    }
}
