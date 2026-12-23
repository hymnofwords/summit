#include <iostream>
#include <string>
using namespace std;

int main() {
    int k; string s; cin >> k >> s;
    int step = ((k % 26) + 26) % 26;
    for (char& c : s) {
        for (int t = 0; t < step; t++) {
            if (c == 'z') c = 'a';
            else if (c == 'Z') c = 'A';
            else if ((c >= 'a' && c < 'z') || (c >= 'A' && c < 'Z')) c++;
        }
    }
    cout << s << '\n';
}
