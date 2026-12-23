// LNG-03.05 Example 2 without stringstream: after each number, look at the next character.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region linesums]
    long long sum = 0, x;
    bool started = false;                // has this line shown any character yet?
    while (true) {
        int c = cin.peek();              // look at the next character without taking it
        if (c == EOF) break;
        started = true;
        if (c == '\n') { cout << sum << "\n"; sum = 0; started = false; cin.get(); }
        else if (isspace(c)) cin.get();
        else { cin >> x; sum += x; }
    }
    if (started) cout << sum << "\n";    // a last line with no line end
    // [endregion]
}
