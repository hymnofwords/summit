#include <iostream>
using namespace std;

// [region overload]
long long shapeArea(long long s) { return s > 0 ? s * s : 0; }
long long shapeArea(long long w, long long h) { return (w > 0 && h > 0) ? w * h : 0; }
// [endregion]

int main() {
    int q, kind;
    cin >> q;
    while (q-- && cin >> kind) {
        if (kind == 1) {
            long long s; cin >> s;
            cout << shapeArea(s) << '\n';
        } else {
            long long w, h; cin >> w >> h;
            cout << shapeArea(w, h) << '\n';
        }
    }
}
