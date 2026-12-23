#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Square 0..2 cut by the line x = 1.");
    puts("");
    puts("| corner | side | kept left |");
    puts("|:---:|:---:|:---:|");
    puts("| (0,0) | left | yes |");
    puts("| (2,0) | right | crossing (1,0) |");
    puts("| (2,2) | right | no |");
    puts("| (0,2) | left | crossing (1,2) then yes |");
}
