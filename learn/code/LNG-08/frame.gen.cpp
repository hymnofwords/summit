#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    cout << uniform_int_distribution<int>(1, 15)(rng) << " "
         << uniform_int_distribution<int>(1, 15)(rng) << "\n";
}
