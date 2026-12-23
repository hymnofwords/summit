// Brute force for "Door codes": builds every code symbol by symbol and checks the two rules.
// Symbols 0 .. A-1 are letters, A .. A+D-1 are digits. Only for small inputs.
#include <iostream>
#include <vector>

long long a, d;
int len;
std::vector<int> code;
long long found;

void build(int pos) {
    if (pos == len) {
        bool startsWithLetter = code[0] < a;
        bool hasDigit = false;
        for (int s : code) if (s >= a) hasDigit = true;
        if (startsWithLetter && hasDigit) found++;
        return;
    }
    for (int s = 0; s < a + d; s++) {
        code[pos] = s;
        build(pos + 1);
    }
}

int main() {
    int t;
    std::cin >> t;
    while (t--) {
        int lo, hi;
        std::cin >> a >> d >> lo >> hi;
        found = 0;
        for (len = lo; len <= hi; len++) {
            code.assign(len, 0);
            build(0);
        }
        std::cout << found << '\n';
    }
    return 0;
}
