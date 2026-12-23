#include <iostream>
#include <random>
#include <string>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    cout << rng() % 501 << '\n';
}
