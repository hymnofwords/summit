#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    while (cin >> n) {
        int s = 0;
        for (; n > 0; n /= 10) s += (int)(n % 10);
        cout << s << "\n";
    }
}
