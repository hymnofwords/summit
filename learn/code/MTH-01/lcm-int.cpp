#include <iostream>
#include <numeric>
using namespace std;

int main() {
    int a = 100000, b = 99999;
    int g = gcd(a, b);
    cout << "lcm in int: " << a / g * b << "\n";         // true value is 9999900000, too big for int
    long long wide = (long long)(a / g) * b;
    cout << "lcm in long long: " << wide << "\n";
    return 0;
}
