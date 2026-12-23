#include <bits/stdc++.h>
using namespace std;
int main() {
    puts("Partitions of 4 and set partitions of 3 items.");
    puts("");
    puts("| integer partition | restricted growth string | blocks |");
    puts("|:---|:---:|:---|");
    puts("| 4 | 000 | {abc} |");
    puts("| 3+1 | 001 | {ab}{c} |");
    puts("| 2+2 | 010 | {ac}{b} |");
    puts("| 2+1+1 | 011 | {a}{bc} |");
    puts("| 1+1+1+1 | 012 | {a}{b}{c} |");
}
