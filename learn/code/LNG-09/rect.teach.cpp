#include <iostream>
using namespace std;

// [region rect]
long long area(long long w, long long h) {
    if (w <= 0 || h <= 0) return 0;
    return w * h;
}

void printBox(long long w, long long h) {
    cout << w << 'x' << h << " -> " << area(w, h) << '\n';
}
// [endregion]

int main() {
    long long w, h;
    cin >> w >> h;
    printBox(w, h);
}
