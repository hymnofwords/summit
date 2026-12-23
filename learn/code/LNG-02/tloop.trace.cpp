// Prints the trace for LNG-02.03: what "while (t--)" does when t starts at 3.
#include <iostream>
int main() {
    int t = 3, check = 0, calls = 0;
    std::cout << "| Check | t when checked | Is it non-zero? | t after t-- | What happens next |\n|---:|---:|---|---:|---|\n";
    while (true) {
        int before = t;
        bool go = (t-- != 0);   // exactly what while (t--) does: test the old value, then decrease
        std::cout << "| " << ++check << " | " << before << " | " << (go ? "yes" : "no") << " | " << t << " | ";
        if (!go) { std::cout << "the loop ends |\n"; break; }
        std::cout << "solve() runs (test case " << ++calls << ") |\n";
    }
    std::cout << "\nsolve() ran " << calls << " times. After the loop, t is " << t << ", not 0.\n";
}
