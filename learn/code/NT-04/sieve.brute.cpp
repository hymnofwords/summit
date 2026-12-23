#include <iostream>
using namespace std;
int main() {
    int n;
    cin >> n;
    long long count = 0, sum = 0;
    for (int v = 2; v <= n; ++v) {
        int d = 2;
        while (v % d) ++d;
        sum += d;
        if (d == v) ++count;
    }
    cout << count << ' ' << sum << "\n";
}
