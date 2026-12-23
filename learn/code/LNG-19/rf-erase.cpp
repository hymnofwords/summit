#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<int> v = {1, 2, 3, 4, 5, 6};
    cout << "erasing the even numbers inside a range-for...\n";
    for (int x : v)
        if (x % 2 == 0) v.erase(find(v.begin(), v.end(), x));
    cout << "done\n";
}
