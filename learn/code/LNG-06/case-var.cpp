// LNG-06.03 A case label must be a constant. Does not compile.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int limit, x;
    cin >> limit >> x;
    switch (x) {
        case limit: cout << "at the limit\n"; break;
    }
}
