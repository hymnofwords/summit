#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("The line through (1,2) and (5,4).\n\n| step | a | b | c |\n|:---|:---:|:---:|:---:|\n");
    int a = 2 - 4, b = 5 - 1, c = -(a * 1 + b * 2);
    printf("| from the points | %d | %d | %d |\n", a, b, c);
    int g = gcd(gcd(a, b), c); a /= g; b /= g; c /= g;
    printf("| divide by the gcd %d | %d | %d | %d |\n", g, a, b, c);
    a = -a; b = -b; c = -c;
    printf("| make a positive | %d | %d | %d |\n", a, b, c);
    printf("\nAt (3,3) the value is %d, at (1,2) it is %d.\n", a * 3 + b * 3 + c, a * 1 + b * 2 + c);
}
