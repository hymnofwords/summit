#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Box -10..10 with the constraints x >= 0, y >= 0, x + y <= 4, in angle order.");
    puts("");
    puts("| direction | constraint | deque after |");
    puts("|:---|:---|:---|");
    puts("| right | y >= 0 | y>=0 |");
    puts("| up-left | x + y <= 4 | y>=0, x+y<=4 |");
    puts("| down | x >= 0 | y>=0, x+y<=4, x>=0 |");
    puts("| result | triangle | area 8 |");
}
