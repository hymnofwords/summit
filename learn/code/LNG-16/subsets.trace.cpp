#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> item{1, 2, 3}, chosen;
int found = 0;

void go(int i) {
    if (i == (int)item.size()) {
        string s = "{";
        for (size_t k = 0; k < chosen.size(); ++k) s += (k ? ", " : "") + to_string(chosen[k]);
        cout << "| " << ++found << " | " << s << "} |\n";
        return;
    }
    go(i + 1);
    chosen.push_back(item[i]);
    go(i + 1);
    chosen.pop_back();
}

int main() {
    cout << "| order found | subset |\n|---:|---|\n";
    go(0);
}
