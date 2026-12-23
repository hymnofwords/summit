// LNG-05.06 Example 1 with if.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region ride]
    int n, limit;
    cin >> n >> limit;
    int allowed = 0, exact = 0;
    while (n--) {
        int h;
        cin >> h;
        if (h >= limit) allowed++;
        if (h == limit) exact++;
    }
    cout << allowed << " " << exact << "\n";
    // [endregion]
}
