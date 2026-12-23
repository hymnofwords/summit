// LNG-06.02 Story: the else belongs to the nearest if, whatever the indentation says. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    bool heating = true;
    int temp = 19;
    if (heating)
        if (temp > 22)
            cout << "turn the heating off\n";
    else
        cout << "turn the heating on\n";
    // [endregion]
}
