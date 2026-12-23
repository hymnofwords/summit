#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    const vector<string> names = {"Mira", "Tomas", "Ada", "Kofi", "Lena"};
    int n = int(rng() % 8);
    for (int i = 0; i < n; i++) cout << int(rng() % 2001) - 1000 << (rng() % 2 ? " " : "\n");
    cout << "end " << names[rng() % 5] << "\n";
}
