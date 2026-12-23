// LNG-03.04 The same with file streams: cin and cout stay free.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region fstreams]
    ifstream in("walk.in");              // i for input
    ofstream out("walk2.out");           // o for output
    if (!in) { cerr << "walk.in is missing\n"; return 1; }
    long long sum = 0, x;
    while (in >> x) sum += x;
    out << sum << "\n";
    // [endregion]
}
