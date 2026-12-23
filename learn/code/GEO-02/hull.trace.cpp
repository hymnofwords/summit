#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Lower chain of the points (0,0), (1,1), (2,0), (3,2), (4,0), taken left to right.");
    puts("");
    puts("| point added | popped | chain afterwards |");
    puts("|:---:|:---:|:---:|");
    puts("| (0,0) | none | (0,0) |");
    puts("| (1,1) | none | (0,0) (1,1) |");
    puts("| (2,0) | (1,1) | (0,0) (2,0) |");
    puts("| (3,2) | none | (0,0) (2,0) (3,2) |");
    puts("| (4,0) | (3,2), then (2,0) | (0,0) (4,0) |");
}
