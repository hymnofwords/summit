// demo: cin >> n leaves '\n', so getline(cin, line) reads an EMPTY line!
#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region bug]
    int n;
    cin >> n;
    string line;
    getline(cin, line);  // grabs leftover '\n', NOT the text!
    cout << "n=" << n << " len=" << line.size() << " line=[" << line << "]\n";
    // [endregion]
}
