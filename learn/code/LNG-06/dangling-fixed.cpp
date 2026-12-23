// LNG-06.02 Story fixed: braces say which if the else belongs to.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region fixed]
    bool heating = true;
    int temp = 19;
    if (heating) {
        if (temp > 22) {
            cout << "turn the heating off\n";
        }
    } else {
        cout << "turn the heating on\n";
    }
    // [endregion]
    cout << "(nothing to do at " << temp << " degrees)\n";
}
