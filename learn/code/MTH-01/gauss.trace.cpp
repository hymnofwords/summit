#include <iostream>
using namespace std;

int main() {
    int n = 10;
    cout << "| pair | first | last | sum |\n|---:|---:|---:|---:|\n";
    for (int i = 1; i <= n / 2; ++i)
        cout << "| " << i << " | " << i << " | " << n + 1 - i << " | " << n + 1 << " |\n";
    cout << "\n" << n / 2 << " pairs of " << n + 1 << " give " << n / 2 * (n + 1) << "\n";
    return 0;
}
