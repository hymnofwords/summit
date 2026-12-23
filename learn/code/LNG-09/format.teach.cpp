#include <iostream>
#include <string>
using namespace std;

// [region format]
// Defaults fill strictly from the right: width defaults to 4, fill to '0'.
string formatPadded(long long x, int width = 4, char fill = '0') {
    string sign = (x < 0) ? "-" : "";
    unsigned long long mag = (x < 0) ? (0ULL - (unsigned long long)x) : (unsigned long long)x;
    string digits = to_string(mag);
    int total = (int)sign.size() + (int)digits.size();
    if (total < width) {
        return sign + string(width - total, fill) + digits;
    }
    return sign + digits;
}
// [endregion]

int main() {
    int q;
    cin >> q;
    while (q--) {
        int mode;
        long long x;
        cin >> mode >> x;
        if (mode == 1) cout << formatPadded(x) << '\n';
        else if (mode == 2) {
            int w; cin >> w;
            cout << formatPadded(x, w) << '\n';
        } else {
            int w; char ch; cin >> w >> ch;
            cout << formatPadded(x, w, ch) << '\n';
        }
    }
}
