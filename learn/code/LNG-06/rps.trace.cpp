// LNG-06.05 Trace: the numbers x, y and (x - y + 3) % 3 for all nine pairs.
#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| First | Second | x | y | (x - y + 3) % 3 | Result |\n|---|---|---:|---:|---:|---|\n";
    string s = "RPS", res[] = {"draw", "first", "second"};
    for (char a : s) for (char b : s) {
        int x = (a == 'P') + 2 * (a == 'S'), y = (b == 'P') + 2 * (b == 'S'), d = (x - y + 3) % 3;
        cout << "| " << a << " | " << b << " | " << x << " | " << y << " | " << d << " | " << res[d] << " |\n";
    }
}
