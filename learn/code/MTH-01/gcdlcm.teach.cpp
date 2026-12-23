#include <iostream>
using namespace std;

long long myGcd(long long a, long long b) {
    while (b != 0) {
        long long r = a % b;
        a = b;
        b = r;
    }
    return a;
}

int main() {
    int t;
    if (!(cin >> t)) return 0;
    while (t--) {
        long long a, b;
        cin >> a >> b;
        long long g = myGcd(a, b);
        cout << g << " " << a / g * b << "\n";
    }
    return 0;
}
