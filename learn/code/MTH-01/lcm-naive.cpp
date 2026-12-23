#include <iostream>
#include <numeric>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;
    long long g = gcd(a, b);
    cout << "a * b / g = " << a * b / g << "\n";    // a * b can pass 9.2e18 before the division
    cout << "a / g * b = " << a / g * b << "\n";
    return 0;
}
