// LNG-06.01 Two lines indented under an if, but without braces only the first belongs to it. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int stock = 5;
    if (stock == 0)
        cout << "sold out\n";
        cout << "order more\n";        // looks inside the if, runs every time
    // [endregion]
}
