#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> a{3, 1, 3, 2, 3, 1};
    sort(a.begin(), a.end());
    cout << "| block starts at i | a[i] | j stops at | length j − i |\n|---:|---:|---:|---:|\n";
    for (size_t i = 0; i < a.size();) {
        size_t j = i;
        while (j < a.size() && a[j] == a[i]) ++j;
        cout << "| " << i << " | " << a[i] << " | " << j << " | " << j - i << " |\n";
        i = j;
    }
}
