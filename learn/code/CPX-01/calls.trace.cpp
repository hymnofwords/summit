#include <bits/stdc++.h>
using namespace std;
long long callsLinear(int n) { if (n == 1) return 1; return 1 + callsLinear(n - 1); }
long long callsDouble(int n) { if (n == 1) return 1; return 1 + 2 * callsDouble(n - 1); }
int main() {
    cout << "| n | calls of f (one call inside) | calls of g (two calls inside) |\n|---:|---:|---:|\n";
    for (int n : {1, 2, 3, 4, 5, 10, 20, 30}) cout << "| " << n << " | " << callsLinear(n) << " | " << callsDouble(n) << " |\n";
}
