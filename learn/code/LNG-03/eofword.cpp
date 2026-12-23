// LNG-03.04 A word among the numbers ends the loop early; the stream says why.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region eofword]
    int x, count = 0;
    while (cin >> x) count++;
    cout << "numbers read: " << count << "\n";
    if (cin.eof()) cout << "stopped: the input ended\n";
    else cout << "stopped: the next thing is not a number\n";
    // [endregion]
}
