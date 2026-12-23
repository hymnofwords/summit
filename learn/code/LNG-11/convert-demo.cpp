#include <iostream>
#include <sstream>
#include <string>
using namespace std;

int main() {
    // [region convert]
    string numStr = "123456789012";
    long long val = stoll(numStr);
    cout << (val + 1) << ' ' << to_string(val + 1) << '\n';

    stringstream ss("42 notanint 99");
    string tok;
    while (ss >> tok) {
        stringstream chk(tok);
        int x;
        if (chk >> x && chk.eof()) cout << "int:" << x << ' ';
        else cout << "word:" << tok << ' ';
    }
    cout << '\n';
    // [endregion]
}
