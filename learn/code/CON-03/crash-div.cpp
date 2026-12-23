// A run-time error with no message at all: the exit code is the only clue.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;
    cout << "dividing " << a << " by " << b << "\n" << flush;
    cout << a / b << "\n";
}
