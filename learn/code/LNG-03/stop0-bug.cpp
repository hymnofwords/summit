// LNG-03.03 Wrong on purpose: stops as soon as either number is zero.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int a, b, id = 0;
    while (cin >> a >> b && (a != 0 && b != 0))
        cout << "Match " << ++id << ": " << a + b << "\n";
}
