#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<int> stackOfN;
int step = 0;

void show(const string& event) {
    cout << "| " << ++step << " | " << event << " | ";
    for (size_t i = 0; i < stackOfN.size(); ++i) cout << (i ? ", " : "") << "factorial(" << stackOfN[i] << ")";
    cout << " |\n";
}

long long factorial(int n) {
    stackOfN.push_back(n);
    show("call factorial(" + to_string(n) + ")");
    long long result = n <= 1 ? 1 : n * factorial(n - 1);
    show("factorial(" + to_string(n) + ") returns " + to_string(result));
    stackOfN.pop_back();
    return result;
}

int main() {
    cout << "| step | what happens | stack, bottom first |\n|---:|---|---|\n";
    factorial(4);
}
