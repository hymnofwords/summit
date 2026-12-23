#include <iostream>
#include <vector>
using namespace std;

int main() {
    vector<int> heights = {170, 155, 162};
    sort(heights.begin(), heights.end());
    cout << heights[0] << "\n";
}
