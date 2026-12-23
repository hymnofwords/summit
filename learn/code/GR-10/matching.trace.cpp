#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Left a, b, c. a likes x; b likes x, y; c likes y, z.\n");
    printf("\n");
    printf("| try | alternating path | matched afterwards |\n");
    printf("|:---:|:---|:---|\n");
    printf("| b first takes x | b-x | b-x |\n");
    printf("| a wants x | a-x, x-b, b-y | a-x, b-y |\n");
    printf("| c | c-z | a-x, b-y, c-z |\n");
}
