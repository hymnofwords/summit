#include <iostream>
#include <string>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        int mode; long long x; cin >> mode >> x;
        int w = 4; char ch = '0';
        if (mode >= 2) cin >> w;
        if (mode == 3) cin >> ch;
        string s = to_string(x);
        if (s[0] == '-') {
            while ((int)s.size() < w) s.insert(1, 1, ch);
        } else {
            while ((int)s.size() < w) s.insert(0, 1, ch);
        }
        cout << s << '\n';
    }
}
