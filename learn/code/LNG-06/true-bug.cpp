// LNG-06.01 Comparing a number with true: true becomes 1, and 2 == 1 is false. Buggy on purpose.
#include <bits/stdc++.h>
using namespace std;
int main() {
    // [region bug]
    int unread = 2;
    if (unread == true) {
        cout << "you have mail\n";
    } else {
        cout << "nothing new\n";
    }
    if (unread) {
        cout << "you have mail\n";
    }
    // [endregion]
}
