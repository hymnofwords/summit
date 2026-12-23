// LNG-05.08 Trace: in which order this compiler calls three functions.
#include <bits/stdc++.h>
using namespace std;

string calls;
int f(char name, int value) {
    calls += name;
    return value;
}
int both(int x, int y) { return x - y; }

int main() {
    cout << "| Expression | Called in this order | Promised by C++? |\n|---|---|---|\n";
    auto row = [&](string text, string promise) { cout << "| `" << text << "` | " << calls << " | " << promise << " |\n"; calls = ""; };
    int r = f('A', 1) + f('B', 2) * f('C', 3); row("A() + B() * C()", "no"); (void)r;
    r = both(f('A', 1), f('B', 2)); row("both(A(), B())", "no");
    r = max(f('A', 1), f('B', 2)); row("max(A(), B())", "no");
    stringstream out; out << f('A', 1) << f('B', 2); row("cout << A() << B()", "yes, since C++17");
    r = f('A', 0) && f('B', 1); row("A() && B(), A is false", "yes"); 
    r = f('A', 1) ? f('B', 2) : f('C', 3); row("A() ? B() : C(), A is true", "yes");
}
