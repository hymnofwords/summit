// LNG-05.07 Trace: the opposite of 'from 9 to 17'.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Hour h | `h >= 9 && h <= 17` | `!(h >= 9 && h <= 17)` | `h < 9 \\|\\| h > 17` | `h < 9 && h > 17` |\n|---:|---|---|---|---|\n" << boolalpha;
    for (int h : {8, 9, 13, 17, 18})
        cout << "| " << h << " | " << (h >= 9 && h <= 17) << " | " << !(h >= 9 && h <= 17) << " | " << (h < 9 || h > 17) << " | " << (h < 9 && h > 17) << " |\n";
}
