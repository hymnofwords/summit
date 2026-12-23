```output
err-two.cpp: In function 'int main()':
err-two.cpp:6:10: error: 'cuot' is not a member of 'std'; did you mean 'cout'?
    6 |     std::cuot << a + b << "\n";
      |          ^~~~
      |          cout
err-two.cpp:7:32: error: expected '}' at end of input
    7 |     std::cout << a * b << "\n";
      |                                ^
err-two.cpp:3:12: note: to match this '{'
    3 | int main() {
      |            ^
```
