// LNG-05.06 A chain of comparisons as in mathematics.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    for (int x : {-5, 5, 50}) cout << (0 < x < 10) << " ";
    cout << "\n";
    // [endregion]
}
