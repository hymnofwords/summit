#include <iostream>
using namespace std;

int main() {
    long long a = 999999998, b = 999999999;   // a/b
    long long c = 999999999, d = 1000000000;  // c/d, a little larger
    cout << "as double:      a/b < c/d is " << ((double)a / b < (double)c / d) << "\n";
    cout << "cross products: a/b < c/d is " << (a * d < c * b) << "\n";
}
