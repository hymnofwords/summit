#include <iostream>
using namespace std;

char* previous = nullptr;

void level(int n) {
    volatile char mark = 0;                        // a local variable; its address shows where the frame is
    char* here = const_cast<char*>(&mark);
    if (previous) cout << "level " << n << ": " << (previous - here) << " bytes below the caller's variable\n";
    previous = here;
    if (n < 3) level(n + 1);
}

int main() { level(0); }
