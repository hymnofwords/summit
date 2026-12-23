#include <bits/stdc++.h>
using namespace std;
struct Loose { char a; int b; char c; };
struct Tight { int b; char a; char c; };
int main() {
    cout << "Sizes on this machine (bytes)\n\n";
    cout << left;
    auto row = [](const char* name, size_t bytes) { cout << setw(28) << name << right << setw(6) << bytes << left << "\n"; };
    row("char, bool", sizeof(char));
    row("short", sizeof(short));
    row("int, float", sizeof(int));
    row("long long, double", sizeof(long long));
    row("long double", sizeof(long double));
    row("a pointer", sizeof(void*));
    row("pair<int, int>", sizeof(pair<int, int>));
    row("pair<long long, int>", sizeof(pair<long long, int>));
    row("array<int, 3>", sizeof(array<int, 3>));
    row("struct { char; int; char }", sizeof(Loose));
    row("struct { int; char; char }", sizeof(Tight));
    cout << "\nWhere the padding goes in the first struct:\n";
    cout << "  a at offset " << offsetof(Loose, a) << ", b at offset " << offsetof(Loose, b) << ", c at offset " << offsetof(Loose, c) << ", total " << sizeof(Loose) << "\n";
    cout << "  b at offset " << offsetof(Tight, b) << ", a at offset " << offsetof(Tight, a) << ", c at offset " << offsetof(Tight, c) << " (reordered), total " << sizeof(Tight) << "\n";
    cout << "\nThe objects themselves, before any elements (the elements live elsewhere):\n";
    row("vector<int> object", sizeof(vector<int>));
    row("string object", sizeof(string));
    row("set<int> object", sizeof(set<int>));
    row("unordered_map<int, int> object", sizeof(unordered_map<int, int>));
    cout << "\nFixed-size bit containers:\n";
    row("bitset<1000>", sizeof(bitset<1000>));
    row("bitset<1000000>", sizeof(bitset<1000000>));
}
