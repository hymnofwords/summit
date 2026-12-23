// LNG-05.08 One variable changed twice in one line.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int i = 5;
    int x = i++ + i++;
    cout << x << " " << i << "\n";
}
