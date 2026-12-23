#include <iostream>
#include <string>
using namespace std;

int main() {
    // [region fixed]
    int n;
    cin >> n;
    string line;
    getline(cin >> ws, line);  // ws skips leftover '\n' and leading spaces
    if (!line.empty() && line.back() == '\r') line.pop_back();
    cout << "n=" << n << " len=" << line.size() << " line=[" << line << "]\n";
    // [endregion]
}
