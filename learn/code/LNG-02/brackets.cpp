// LNG-02.06 Brackets around each parameter are not enough, and two books' loop macros differ.
#include <bits/stdc++.h>
using namespace std;

// [region square]
#define SQUARE(x) (x) * (x)             // brackets around each parameter only
#define SQUARE_SAFE(x) ((x) * (x))      // and around the whole result
constexpr long long square(long long x) { return x * x; }   // a function: no surprises

void squares() {
    cout << 100 / SQUARE(5) << " " << 100 / SQUARE_SAFE(5) << " " << 100 / square(5) << "\n";
}
// [endregion]

// [region loops]
#define REP(i, a, b) for (int i = a; i <= b; i++)     // goes up to b, b included
#define rep(i, a, b) for (int i = a; i < (b); i++)    // stops before b

void loops() {
    REP(i, 0, 3) cout << i << " ";
    cout << "| ";
    rep(i, 0, 3) cout << i << " ";
    cout << "\n";
}
// [endregion]

int main() {
    squares();
    loops();
}
