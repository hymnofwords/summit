```output
err-three.cpp: In function 'int main()':
err-three.cpp:5:5: error: expected initializer before 'std'
    5 |     std::cin >> a >> b;
      |     ^~~
err-three.cpp:6:10: error: 'cuot' is not a member of 'std'; did you mean 'cout'?
    6 |     std::cuot << a + b << "\n";
      |          ^~~~
      |          cout
err-three.cpp:6:22: error: 'b' was not declared in this scope
    6 |     std::cuot << a + b << "\n";
      |                      ^
err-three.cpp:7:32: error: expected '}' at end of input
    7 |     std::cout << a * b << "\n";
      |                                ^
err-three.cpp:3:12: note: to match this '{'
    3 | int main() {
      |            ^
```
