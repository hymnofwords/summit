#include <bits/stdc++.h>
using namespace std;
int main() {
    int counter = 10;
    auto byValue = [counter]() mutable { return ++counter; };
    auto byRef = [&counter]() { return ++counter; };
    cout << "counter starts at 10. byValue = `[counter]() mutable { return ++counter; }`, byRef = `[&counter]() { return ++counter; }`\n\n";
    cout << "| step | call | returns | counter outside afterwards |\n|---:|---|---:|---:|\n";
    int step = 0;
    auto row = [&](const char* call, int r) { cout << "| " << ++step << " | `" << call << "` | " << r << " | " << counter << " |\n"; };
    row("byValue()", byValue());
    row("byValue()", byValue());
    row("byRef()", byRef());
    row("byValue()", byValue());
    row("byRef()", byRef());
}
