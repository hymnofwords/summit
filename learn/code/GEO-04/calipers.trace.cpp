#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Hexagon (0,0) (4,0) (6,2) (4,4) (0,4) (-2,2): the opposite corner moves forward only.");
    puts("");
    puts("| edge from | farthest corner from that edge | squared distances checked |");
    puts("|:---|:---|:---:|");
    puts("| (-2,2) | (6,2) | 64, 40 |");
    puts("| (0,0) | (4,4) | 32, 16 |");
    puts("| (4,0) | (0,4) | 32, 40 |");
    puts("| (6,2) | (-2,2) | 64, 40 |");
}
