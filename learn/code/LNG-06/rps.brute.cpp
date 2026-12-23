// LNG-06.05 Check: the 3 x 3 table of results, written out.
#include <bits/stdc++.h>
using namespace std;
int main() {
    char a, b; cin >> a >> b;
    string names = "RPS";
    string table[3][3] = {{"draw", "second", "first"},    // R against R, P, S
                          {"first", "draw", "second"},    // P
                          {"second", "first", "draw"}};   // S
    cout << table[names.find(a)][names.find(b)] << "\n";
}
