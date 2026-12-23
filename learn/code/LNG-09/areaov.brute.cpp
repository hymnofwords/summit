#include <iostream>
using namespace std;

int main() {
    int q;
    cin >> q;
    while (q--) {
        int kind;
        cin >> kind;
        if (kind == 1) {
            long long s; cin >> s;
            cout << (s > 0 ? s * s : 0) << '\n';
        } else {
            long long w, h; cin >> w >> h;
            cout << (w > 0 && h > 0 ? w * h : 0) << '\n';
        }
    }
}
