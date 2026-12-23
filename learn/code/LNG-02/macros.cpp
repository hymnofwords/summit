// LNG-02.06 Three macros that look right and are not.
// [region macros]
#include <bits/stdc++.h>
using namespace std;

#define AREA(w, h) w * h
#define BIGGER(a, b) ((a) > (b) ? (a) : (b))
#define N 1e5 + 5

int main() {
    cout << AREA(2 + 3, 4) << "\n";     // meant: (2 + 3) * 4 = 20
    int x = 5, y = 3;
    int z = BIGGER(x++, y);             // meant: z = 5, then x becomes 6
    cout << z << " " << x << "\n";
    cout << 2 * N << "\n";              // meant: 2 * 100005 = 200010
}
// [endregion]
