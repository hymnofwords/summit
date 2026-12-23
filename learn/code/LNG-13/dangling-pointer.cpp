#include <iostream>
using namespace std;

int* pickBest(int a, int b) {
    int best = a > b ? a : b;
    return &best;                        // best dies at the closing brace
}

int main() {
    int* p = pickBest(3, 8);
    cout << *p << "\n";
}
