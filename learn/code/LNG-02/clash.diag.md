```output
clash.cpp: In function 'int main()':
clash.cpp:8:5: error: reference to 'count' is ambiguous
    8 |     count++;
      |     ^~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:89,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:53,
                 from clash.cpp:2:
C:/msys64/ucrt64/include/c++/15.2.0/pstl/glue_algorithm_defs.h:102:1: note: candidates are: 'template<class _ExecutionPolicy, class _ForwardIterator, class _Tp> __pstl::__internal::__enable_if_execution_policy<_ExecutionPolicy, typename std::iterator_traits<_II>::difference_type> std::count(_ExecutionPolicy&&, _ForwardIterator, _ForwardIterator, const _Tp&)'
  102 | count(_ExecutionPolicy&& __exec, _ForwardIterator __first, _ForwardIterator __last, const _Tp& __value);
      | ^~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:63:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:4070:5: note:                 'template<class _IIter, class _Tp> constexpr typename std::iterator_traits<_Iterator>::difference_type std::count(_IIter, _IIter, const _Tp&)'
 4070 |     count(_InputIterator __first, _InputIterator __last, const _Tp& __value)
      |     ^~~~~
clash.cpp:5:5: note:                 'int count'
    5 | int count = 0;              // a global variable that counts something
      |     ^~~~~
clash.cpp:9:13: error: reference to 'count' is ambiguous
    9 |     cout << count << "\n";
      |             ^~~~~
C:/msys64/ucrt64/include/c++/15.2.0/pstl/glue_algorithm_defs.h:102:1: note: candidates are: 'template<class _ExecutionPolicy, class _ForwardIterator, class _Tp> __pstl::__internal::__enable_if_execution_policy<_ExecutionPolicy, typename std::iterator_traits<_II>::difference_type> std::count(_ExecutionPolicy&&, _ForwardIterator, _ForwardIterator, const _Tp&)'
  102 | count(_ExecutionPolicy&& __exec, _ForwardIterator __first, _ForwardIterator __last, const _Tp& __value);
      | ^~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:4070:5: note:                 'template<class _IIter, class _Tp> constexpr typename std::iterator_traits<_Iterator>::difference_type std::count(_IIter, _IIter, const _Tp&)'
 4070 |     count(_InputIterator __first, _InputIterator __last, const _Tp& __value)
      |     ^~~~~
clash.cpp:5:5: note:                 'int count'
    5 | int count = 0;              // a global variable that counts something
      |     ^~~~~
```
