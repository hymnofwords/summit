// LNG-04.04: division by zero, for decimals and for whole numbers.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int people;
    cin >> people;
    cout << 10.0 / people << endl;
    cout << 10 / people << endl;
}
