#include <bits/stdc++.h>
using namespace std;
// The submasks of 1011 (= 11), from the mask down to 0, with sub = (sub - 1) & mask.
string bin(int x) { string b; for (int k = 3; k >= 0; --k) b += char('0' + (x >> k & 1)); return b; }
int main() {
    int mask = 11;
    printf("| step | sub | sub - 1 | (sub - 1) & mask = next sub |\n|---:|:---:|:---:|:---:|\n");
    int step = 0;
    for (int sub = mask;; sub = (sub - 1) & mask) {
        int next = (sub - 1) & mask;
        if (sub == 0) { printf("| %d | %s | (stop) | (stop) |\n", ++step, bin(sub).c_str()); break; }
        printf("| %d | %s | %s | %s |\n", ++step, bin(sub).c_str(), bin(sub - 1).c_str(), bin(next).c_str());
    }
    printf("\n%d submasks = 2^3, because the mask has 3 one-bits\n", step);
}
