#include <iostream>
using namespace std;

// [region rect]
long long area(long long w, long long h) {
    return (w > 0 && h > 0) ? w * h : 0;
}
// [endregion]

int main() {
    long long w, h;
    if (cin >> w >> h) {
        cout << w << 'x' << h << " -> " << area(w, h) << '\n';
    }
}
