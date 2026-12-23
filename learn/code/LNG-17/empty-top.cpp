#include <bits/stdc++.h>
using namespace std;

int main() {
    stack<int> s;
    s.push(1);
    s.pop();
    cout << "the stack is empty, asking for top\n" << flush;
    cout << s.top() << "\n";
}
