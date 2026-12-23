#include <iostream>
using namespace std;

// [region overload]
// Same name, distinct parameter counts: square vs rectangle.
long long shapeArea(long long side) {
    return (side > 0) ? side * side : 0;
}

long long shapeArea(long long width, long long height) {
    return (width > 0 && height > 0) ? width * height : 0;
}
// [endregion]

int main() {
    int q;
    cin >> q;
    while (q--) {
        int kind;
        cin >> kind;
        if (kind == 1) {
            long long s;
            cin >> s;
            cout << shapeArea(s) << '\n';
        } else {
            long long w, h;
            cin >> w >> h;
            cout << shapeArea(w, h) << '\n';
        }
    }
}
