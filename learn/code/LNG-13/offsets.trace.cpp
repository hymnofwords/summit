#include <iostream>
using namespace std;

int main() {
    int a[5] = {10, 20, 30, 40, 50};
    long long b[5] = {};
    char c[5] = {};
    const char* a0 = (const char*)&a[0];
    const char* b0 = (const char*)&b[0];
    cout << "| i | a[i] (int) | bytes from &a[0] | long long: bytes from &b[0] | char: bytes from &c[0] |\n|---:|---:|---:|---:|---:|\n";
    for (int i = 0; i < 5; ++i)
        cout << "| " << i << " | " << a[i] << " | " << (const char*)&a[i] - a0 << " | " << (const char*)&b[i] - b0 << " | " << &c[i] - &c[0] << " |\n";
}
