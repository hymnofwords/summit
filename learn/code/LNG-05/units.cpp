// LNG-05.02 One number split into several units.
#include <bits/stdc++.h>
using namespace std;

int main() {
    // [region units]
    int seconds = 7384;
    cout << seconds / 3600 << " h " << seconds / 60 % 60 << " min " << seconds % 60 << " s\n";
    int code = 52907;
    cout << code % 10 << " " << code / 10 % 10 << " " << code % 100 << "\n";
    // [endregion]
}
