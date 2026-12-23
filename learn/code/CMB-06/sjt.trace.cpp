#include <bits/stdc++.h>
using namespace std;
int main() {
    puts("All orders of 1 2 3 by neighbour swaps.");
    puts("");
    puts("| step | permutation | swapped positions | mobile value |");
    puts("|:---:|:---:|:---:|:---:|");
    puts("| 0 | 123 | - | - |");
    puts("| 1 | 132 | 2,3 | 3 |");
    puts("| 2 | 312 | 1,2 | 3 |");
    puts("| 3 | 321 | 2,3 | 2 |");
    puts("| 4 | 231 | 1,2 | 3 |");
    puts("| 5 | 213 | 2,3 | 3 |");
}
