#include <iostream>
using namespace std;

int main() {
    long long a = 18, b = 30;
    int step = 0;
    cout << "| Step | a | b | a % b |\n|---:|---:|---:|---:|\n";
    while (b != 0) {
        long long r = a % b;
        cout << "| " << ++step << " | " << a << " | " << b << " | " << r << " |\n";
        a = b;
        b = r;
    }
    cout << "| done | **" << a << "** | 0 | — |\n";
}
