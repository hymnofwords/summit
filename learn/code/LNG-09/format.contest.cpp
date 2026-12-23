#include <iostream>
#include <string>
using namespace std;

// [region format]
string formatPadded(long long x, int width = 4, char fill = '0') {
    string s = (x < 0 ? "-" : "");
    unsigned long long m = x < 0 ? 0ULL - (unsigned long long)x : (unsigned long long)x;
    string d = to_string(m);
    int pad = width - (int)s.size() - (int)d.size();
    return s + (pad > 0 ? string(pad, fill) : "") + d;
}
// [endregion]

int main() {
    int q, mode;
    cin >> q;
    while (q-- && cin >> mode) {
        long long x; cin >> x;
        if (mode == 1) cout << formatPadded(x) << '\n';
        else if (mode == 2) { int w; cin >> w; cout << formatPadded(x, w) << '\n'; }
        else { int w; char ch; cin >> w >> ch; cout << formatPadded(x, w, ch) << '\n'; }
    }
}
