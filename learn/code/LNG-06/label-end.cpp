// LNG-06.03 A label right before the closing brace, as in MC's example.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int count = 2;
    switch (count) {
        case 2: cout << "++\n";
        [[fallthrough]];
        case 1: cout << "+\n";
        [[fallthrough]];
        case 0:
    }
}
