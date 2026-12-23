#include <iostream>
using namespace std;

// Print the times in [first, stop), then return their count.
int emit(int first, int gap, int stop) {
    int n = 0;
    for (int t = first; t < stop; t += gap) {
        cout << t << '\n';
        ++n;
    }
    return n;
}

int main() {
    int a, d, b;
    cin >> a >> d >> b;
    int n = emit(a, d, b);
    cout << "END " << n << '\n';
}
