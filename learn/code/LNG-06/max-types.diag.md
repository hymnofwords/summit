```output
max-types.cpp: In function 'int main()':
max-types.cpp:7:16: error: no matching function for call to 'max(int&, long long int&)'
    7 |     cout << max(a, b) << "\n";
      |             ~~~^~~~~~
max-types.cpp:7:16: note: there are 4 candidates
In file included from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:62,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:53,
                 from max-types.cpp:2:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:258:5: note: candidate 1: 'template<class _Tp> constexpr const _Tp& std::max(const _Tp&, const _Tp&)'
  258 |     max(const _Tp& __a, const _Tp& __b)
      |     ^~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:258:5: note: template argument deduction/substitution failed:
max-types.cpp:7:16: note:   deduced conflicting types for parameter 'const _Tp' ('int' and 'long long int')
    7 |     cout << max(a, b) << "\n";
      |             ~~~^~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:304:5: note: candidate 2: 'template<class _Tp, class _Compare> constexpr const _Tp& std::max(const _Tp&, const _Tp&, _Compare)'
  304 |     max(const _Tp& __a, const _Tp& __b, _Compare __comp)
      |     ^~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:304:5: note: candidate expects 3 arguments, 2 provided
In file included from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:63:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:5784:5: note: candidate 3: 'template<class _Tp> constexpr _Tp std::max(initializer_list<_Tp>)'
 5784 |     max(initializer_list<_Tp> __l)
      |     ^~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:5784:5: note: candidate expects 1 argument, 2 provided
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:5794:5: note: candidate 4: 'template<class _Tp, class _Compare> constexpr _Tp std::max(initializer_list<_Tp>, _Compare)'
 5794 |     max(initializer_list<_Tp> __l, _Compare __comp)
      |     ^~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:5794:5: note: template argument deduction/substitution failed:
max-types.cpp:7:16: note:   mismatched types 'std::initializer_list<_Tp>' and 'int'
    7 |     cout << max(a, b) << "\n";
      |             ~~~^~~~~~
```
