```output
contains.cpp: In function 'int main()':
contains.cpp:7:13: error: 'class std::map<std::__cxx11::basic_string<char>, int>' has no member named 'contains'
    7 |     if (age.contains("Ana")) std::cout << age["Ana"] << "\n";   // contains() is new in C++20
      |             ^~~~~~~~
```
