#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

int main() {
    cout << "int*              " << sizeof(int*) << "\n";
    cout << "long long*        " << sizeof(long long*) << "\n";
    cout << "vector<int>       " << sizeof(vector<int>) << "\n";
    cout << "string            " << sizeof(string) << "\n";
    cout << "unique_ptr<int>   " << sizeof(unique_ptr<int>) << "\n";
    cout << "shared_ptr<int>   " << sizeof(shared_ptr<int>) << "\n";
}
