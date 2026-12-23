// LNG-03.06 Timing program: reads n numbers and prints each one doubled, one per line.
// Usage: tie on|off < nums.in   (sync_with_stdio(false) in both; "off" also unties cin from cout)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    if (argc > 1 && string(argv[1]) == "off") cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 0; i < n; i++) {
        int x;
        cin >> x;               // with the tie on, cout is flushed before every read
        cout << 2 * x << '\n';
    }
}
