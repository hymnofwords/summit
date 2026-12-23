#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("Edges a-x, b-x, b-y, c-y. Maximum matching a-x, b-y; c is free.\n");
    printf("\n");
    printf("| reached from free c | how |\n");
    printf("|:---:|:---|\n");
    printf("| c | free left vertex |\n");
    printf("| y | edge c-y |\n");
    printf("| b | matched edge y-b |\n");
    printf("| x | edge b-x |\n");
    printf("| a | matched edge x-a |\n");
    printf("\n");
    printf("Cover = unreached left (none) plus reached right (x, y): size 2.\n");
}
