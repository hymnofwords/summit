// LNG-06.03 Two cases with the same value. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int m = 6;
    switch (m) {
        case 4: case 6: cout << "30\n"; break;
        case 6: cout << "summer\n"; break;
    }
}
