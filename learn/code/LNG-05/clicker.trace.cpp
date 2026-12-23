// LNG-05.05 Trace: what a line shows and what is stored afterwards.
#include <bits/stdc++.h>
using namespace std;

int main() {
    int people = 20;
    cout << "| Line | Shown | `people` afterwards |\n|---|---:|---:|\n";
    auto row = [&](string line, int shown) { cout << "| `" << line << "` | " << shown << " | " << people << " |\n"; };
    int shown;
    shown = people++; row("cout << people++;", shown);
    shown = ++people; row("cout << ++people;", shown);
    shown = people--; row("cout << people--;", shown);
    shown = --people; row("cout << --people;", shown);
    shown = people += 5; row("cout << (people += 5);", shown);
}
