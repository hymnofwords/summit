// LNG-06.04 Example 1: "no new messages", "1 new message", "5 new messages".
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region messages]
    int n;
    cin >> n;
    if (n == 0) {
        cout << "no new messages\n";
    } else {
        cout << n << " new message" << (n == 1 ? "" : "s") << "\n";
    }
    // [endregion]
}
