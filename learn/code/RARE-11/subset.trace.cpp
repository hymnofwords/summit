#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 1000000007;
int main() {
    puts("f = 1 2 3 4 and g = 5 6 7 8 over two items.");
    puts("");
    puts("| set | pairs added | h |");
    puts("|:---:|:---|:---:|");
    puts("| empty | 1*5 | 5 |");
    puts("| {a} | 1*6 + 2*5 | 16 |");
    puts("| {b} | 1*7 + 3*5 | 22 |");
    puts("| {a,b} | 1*8 + 2*7 + 3*6 + 4*5 | 60 |");
}
