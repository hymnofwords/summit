#include <iostream>
using namespace std;
typedef __int128 L;

L g(L a, L b) { while (b) { L r = a % b; a = b; b = r; } return a; }

void print(L x) {
    if (x == 0) { cout << 0; return; }
    string s;
    while (x > 0) { s.insert(s.begin(), char('0' + (int)(x % 10))); x /= 10; }
    cout << s;
}

int main() {
    int t;
    if (!(cin >> t)) return 0;
    const L LIM = (L)1000000000000000000LL;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        L prod = (L)a * (L)b;
        L l = prod / g(a, b);
        if (l > LIM) cout << "TOOBIG\n";
        else { print(l); cout << "\n"; }
    }
    return 0;
}
