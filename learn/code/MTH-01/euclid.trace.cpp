#include <iostream>
using namespace std;

int main() {
    long long a = 252, b = 105;
    cout << "| step | a | b | a % b |\n|---:|---:|---:|---:|\n";
    int step = 0;
    while (b != 0) {
        cout << "| " << ++step << " | " << a << " | " << b << " | " << a % b << " |\n";
        long long r = a % b;
        a = b;
        b = r;
    }
    cout << "| " << ++step << " | " << a << " | " << b << " | stop, b is 0 |\n";
    cout << "\ngcd = " << a << "\n";
    return 0;
}
