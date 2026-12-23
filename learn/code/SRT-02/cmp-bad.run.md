```output
sorting 50 equal numbers with a <= comparator ...
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algo.h:4872:
In function:
    constexpr void std::sort(_RAIter, _RAIter, _Compare) [with _RAIter = 
    gnu_debug::_Safe_iterator<gnu_cxx::normal_iterator<int*, vector<int, 
    allocator<int> > >, debug::vector<int>, random_access_iterator_tag>; 
    _Compare = main()::<lambda(int, int)>]

Error: comparison doesn't meet irreflexive requirements, assert(!(a < a)).

Objects involved in the operation:
    instance "functor" @ (address) {
      type = main::{lambda(int, int)#1};
    }
    iterator::value_type "ordered type"  {
      type = int;
    }
```

Exit code: 3221226505 (0xC0000409)
