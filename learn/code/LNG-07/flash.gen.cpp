#include <iostream>
#include <random>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    cout << rng()%41 << ' ' << 1+rng()%12 << ' ' << rng()%101 << '\n';
}
