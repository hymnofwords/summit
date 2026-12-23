// LNG-02.01 The same name inside main is fine: the local variable hides the library's count.
// [region local]
#include <bits/stdc++.h>
using namespace std;

int main() {
    int count = 0;          // local: lives inside main only
    count++;
    cout << count << "\n";
}
// [endregion]
