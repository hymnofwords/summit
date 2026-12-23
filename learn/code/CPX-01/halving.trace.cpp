#include <bits/stdc++.h>
using namespace std;
int main() {
    cout << "Halving 1000 until nothing is left:\n\n| step | value of i |\n|---:|---:|\n";
    int step = 0;
    for (long long i = 1000; i >= 1; i /= 2) cout << "| " << ++step << " | " << i << " |\n";
    cout << "\nSteps: " << step << ", and log2(1000) is " << fixed << setprecision(2) << log2(1000.0) << ".\n";
}
