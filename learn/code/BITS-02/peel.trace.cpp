#include <bits/stdc++.h>
using namespace std;
// Blowing out the candles of 44 = 101100, lowest first, with x &= x - 1.
string bin(int x) { string b; for (int k = 5; k >= 0; --k) b += char('0' + (x >> k & 1)); return b; }
int main() {
    int x = 44;
    printf("| step | x | x - 1 | x & (x - 1) | bit removed (x & -x) |\n|---:|:---:|:---:|:---:|---:|\n");
    int step = 0;
    while (x) {
        int next = x & (x - 1);
        printf("| %d | %s | %s | %s | %d |\n", ++step, bin(x).c_str(), bin(x - 1).c_str(), bin(next).c_str(), x & -x);
        x = next;
    }
    printf("\n3 steps for 3 one-bits: the loop runs once per set bit, not once per bit position\n");
}
