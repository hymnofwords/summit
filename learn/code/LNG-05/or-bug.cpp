// LNG-05.07 'x is 1 or 2' translated word by word.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region bug]
    for (int x : {1, 2, 7}) cout << (x == 1 || 2) << " ";
    cout << "\n";
    // [endregion]
}
