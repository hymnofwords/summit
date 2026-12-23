// LNG-05.06 Trace: six comparisons just below, at and just above the limit.
#include <bits/stdc++.h>
using namespace std;

int main() {
    cout << "| Height h | `h < 120` | `h <= 120` | `h > 120` | `h >= 120` | `h == 120` | `h != 120` |\n|---:|---|---|---|---|---|---|\n" << boolalpha;
    for (int h : {119, 120, 121})
        cout << "| " << h << " | " << (h < 120) << " | " << (h <= 120) << " | " << (h > 120) << " | " << (h >= 120) << " | " << (h == 120) << " | " << (h != 120) << " |\n";
}
