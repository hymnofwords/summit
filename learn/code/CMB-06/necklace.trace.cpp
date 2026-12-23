#include <bits/stdc++.h>
using namespace std;
int main() {
    puts("Binary words of length 4 visited by FKM.");
    puts("");
    puts("| word | Lyndon prefix length p | 4 divisible by p | added to sequence |");
    puts("|:---:|:---:|:---:|:---:|");
    puts("| 0000 | 1 | yes | 0 |");
    puts("| 0001 | 4 | yes | 0001 |");
    puts("| 0010 | 3 | no | - |");
    puts("| 0011 | 4 | yes | 0011 |");
    puts("| 0101 | 2 | yes | 01 |");
    puts("| 0110 | 3 | no | - |");
    puts("| 0111 | 4 | yes | 0111 |");
    puts("| 1111 | 1 | yes | 1 |");
}
