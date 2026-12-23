// LNG-06.03 GCC accepts case ranges, but they are not standard C++.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int score = 87;
    switch (score / 10) {
        case 9 ... 10: cout << "A\n"; break;
        case 7 ... 8: cout << "B\n"; break;
        default: cout << "C\n";
    }
}
