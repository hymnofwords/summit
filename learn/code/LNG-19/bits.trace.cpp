#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "| x (8 bits) | binary | popcount | countl_zero | countr_zero | bit_width | bit_floor | bit_ceil |\n|---:|---|---:|---:|---:|---:|---:|---:|\n";
    for (unsigned char x : {1, 6, 40, 64, 100, 128, 255}) {
        cout << "| " << (int)x << " | " << bitset<8>(x) << " | " << popcount(x) << " | " << countl_zero(x) << " | " << countr_zero(x)
             << " | " << bit_width(x) << " | " << (int)bit_floor(x) << " | " << (x > 128 ? string("overflow") : to_string((int)bit_ceil(x))) << " |\n";
    }
}
