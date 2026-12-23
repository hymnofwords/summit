// LNG-05.03 Two lines that the compiler warns about.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int n = 6;
    bool weekend = true, holiday = false, rain = true;
    if (n & 1 == 0) cout << "even\n";
    if (weekend || holiday && rain) cout << "stay at home\n";
}
