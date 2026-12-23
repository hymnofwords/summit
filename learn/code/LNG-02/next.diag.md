```output
next.cpp: In function 'int main()':
next.cpp:8:13: error: reference to 'next' is ambiguous
    8 |     cout << next << "\n";
      |             ^~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:66,
                 from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:62,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:53,
                 from next.cpp:2:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator_base_funcs.h:234:5: note: candidates are: 'template<class _InputIterator> constexpr _InputIterator std::next(_InputIterator, typename iterator_traits<_Iter>::difference_type)'
  234 |     next(_InputIterator __x, typename
      |     ^~~~
next.cpp:5:5: note:                 'int next'
    5 | int next = 5;
      |     ^~~~
```
