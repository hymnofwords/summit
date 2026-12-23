#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Square (0,0), (4,0), (4,4), (0,4): the pointer only moves forward.");
    puts("");
    puts("| edge | farthest vertex | squared distances |");
    puts("|:---:|:---:|:---:|");
    puts("| (0,0)-(4,0) | (4,4) | 32, 16 |");
    puts("| (4,0)-(4,4) | (0,4) | 32, 16 |");
    puts("| (4,4)-(0,4) | (0,0) | 32, 16 |");
    puts("| (0,4)-(0,0) | (4,0) | 32, 16 |");
}
