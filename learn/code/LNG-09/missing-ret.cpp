// demo: omits a return value on the fall-through path (UB!)
#include <iostream>
using namespace std;

// [region bug]
int signOf(int x) {
    if (x > 0) return 1;
    if (x < 0) return -1;
    // forgot: return 0;
}
// [endregion]

int main() {
    cout << signOf(5) << ' ' << signOf(-3) << ' ' << signOf(0) << '\n';
}
