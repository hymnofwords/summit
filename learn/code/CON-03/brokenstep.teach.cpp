#include <bits/stdc++.h>
using namespace std;

int main() {
    long long limit, value;
    int q;
    cin >> limit >> value >> q;
    for (int i = 1; i <= q; ++i) {
        char op;
        long long x;
        cin >> op >> x;
        bool broken = false;
        if (op == '+') broken = x > limit - value;                    // value + x > limit, without overflow
        else if (op == '-') broken = x > value;                       // value - x < 0
        else broken = x != 0 && value > limit / x;                    // value * x > limit, without overflow
        if (broken) { cout << i << "\n"; return 0; }
        if (op == '+') value += x;
        else if (op == '-') value -= x;
        else value *= x;
    }
    cout << 0 << "\n";
}
