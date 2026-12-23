// LNG-05.03 A shift is weaker than a minus.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region shift]
    int n = 5;
    cout << (1 << n - 1) << " " << ((1 << n) - 1) << "\n";
    // [endregion]
}
