#include <iostream>
#include <vector>
using namespace std;

int table[5];                            // static storage: zeroed before main

int main() {
    vector<int> v(5);                    // vector: zeroed by its constructor
    int local[5] = {};                   // local: zeroed only because of = {}
    for (int x : table) cout << x << " ";
    for (int x : v) cout << x << " ";
    for (int x : local) cout << x << " ";
    cout << "\n";
}
