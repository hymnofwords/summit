```output
searching in an unsorted vector
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:1542:
In function:
    constexpr _ForwardIterator std::lower_bound(_ForwardIterator, 
    _ForwardIterator, const _Tp&) [with _ForwardIterator = 
    gnu_debug::_Safe_iterator<gnu_cxx::normal_iterator<int*, vector<int, 
    allocator<int> > >, debug::vector<int>, random_access_iterator_tag>; _Tp 
    = int]

Error: elements in iterator range [first, last) are not partitioned by the 
value __val.

Objects involved in the operation:
    iterator "first" @ (address) {
      type = gnu_cxx::normal_iterator<int*, std::vector<int, std::allocator<int> > > (mutable iterator);
      state = dereferenceable (start-of-sequence);
      references sequence with type 'std::debug::vector<int, std::allocator<int> >' @ (address)
    }
    iterator "last" @ (address) {
      type = gnu_cxx::normal_iterator<int*, std::vector<int, std::allocator<int> > > (mutable iterator);
      state = past-the-end;
      references sequence with type 'std::debug::vector<int, std::allocator<int> >' @ (address)
    }
```

Exit code: 3221226505 (0xC0000409)
