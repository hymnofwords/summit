#include <bits/stdc++.h>
using namespace std;
int main() {
    auto mul = [](array<long long, 4> x, array<long long, 4> y) { return array<long long, 4>{x[0]*y[0]+x[1]*y[2], x[0]*y[1]+x[1]*y[3], x[2]*y[0]+x[3]*y[2], x[2]*y[1]+x[3]*y[3]}; };
    array<long long, 4> r = {1, 0, 0, 1}, b = {1, 1, 1, 0};
    printf("The Fibonacci matrix raised to the 10th power. 10 is 1010 in binary.\n\n| bit of 10 | power held by base | taken into result? | result top row |\n|:---:|:---:|:---:|:---:|\n");
    int e = 10, p = 1;
    while (e) {
        bool on = e & 1;
        if (on) r = mul(r, b);
        printf("| %d | %d | %s | %lld, %lld |\n", e & 1, p, on ? "yes" : "no", r[0], r[1]);
        b = mul(b, b); e >>= 1; p *= 2;
    }
    printf("\nTop-right entry %lld is F(10).\n", r[1]);
}
