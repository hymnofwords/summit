#include <iostream>
#include <string>
#include <climits>
using namespace std;

string str(unsigned __int128 x) {
    string s;
    do { s += char('0' + (int)(x % 10)); x /= 10; } while (x);
    return string(s.rbegin(), s.rend());
}

int main() {
    unsigned __int128 f = 1;
    cout << "largest long long: " << LLONG_MAX << "\n";
    for (int n = 1; n <= 22; ++n) {
        f *= n;
        if (n >= 19) cout << n << "! = " << str(f) << (f > (unsigned __int128)LLONG_MAX ? "   too big for long long" : "") << "\n";
    }
}
