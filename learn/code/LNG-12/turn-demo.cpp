#include <iostream>
using namespace std;

// Shows why (d - 1) % 4 breaks when d == 0.
int main() {
    int d = 0;
    cout << "(0 - 1) % 4 = " << (d - 1) % 4 << '\n';
    cout << "(0 + 3) % 4 = " << (d + 3) % 4 << '\n';
    return 0;
}
