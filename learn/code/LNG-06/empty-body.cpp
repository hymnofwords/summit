// LNG-06.01 A semicolon right after the condition is an empty body. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int stock = 5;
    if (stock == 0);
    {
        cout << "sold out\n";          // runs every time
    }
    // [endregion]
}
