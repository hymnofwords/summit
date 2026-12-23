#include <iostream>
#include <vector>
using namespace std;

int main() {
    int rows = 4, cols = 5;
    vector<long long> row(cols, 1);
    cout << "| row | the one row kept in memory |\n|---:|---|\n";
    for (int r = 0; r < rows; ++r) {
        if (r > 0) for (int c = 1; c < cols; ++c) row[c] += row[c - 1];
        cout << "| " << r << " | ";
        for (int c = 0; c < cols; ++c) cout << row[c] << (c + 1 < cols ? ", " : " |\n");
    }
}
