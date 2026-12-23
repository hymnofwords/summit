#include <iostream>
#include <string>
using namespace std;

int main() {
    string s; getline(cin, s);
    int d = 0, v = 0, c = 0;
    for (char ch : s) {
        if (ch >= '0' && ch <= '9') d++;
        else if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            char lo = (ch >= 'A' && ch <= 'Z') ? (char)(ch - 'A' + 'a') : ch;
            if (lo == 'a' || lo == 'e' || lo == 'i' || lo == 'o' || lo == 'u') v++;
            else c++;
        }
    }
    cout << d << ' ' << v << ' ' << c << '\n';
}
