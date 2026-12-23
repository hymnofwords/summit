// demo: passes by value instead of reference, so caller values never swap!
#include <iostream>
using namespace std;

// [region bug]
void badSwap(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
}
// [endregion]

int main() {
    int x = 3, y = 8;
    badSwap(x, y);
    cout << x << ' ' << y << '\n';
}
