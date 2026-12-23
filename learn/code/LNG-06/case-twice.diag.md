```output
case-twice.cpp: In function 'int main()':
case-twice.cpp:8:9: error: duplicate case value
    8 |         case 6: cout << "summer\n"; break;
      |         ^~~~
case-twice.cpp:7:17: note: previously used here
    7 |         case 4: case 6: cout << "30\n"; break;
      |                 ^~~~
```
