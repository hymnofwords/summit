```output
list: the first iterator still reads 1 after 1000 push_backs
vector: now reading through the old iterator ...
C:/msys64/ucrt64/include/c++/15.2.0/debug/safe_iterator.h:352:
In function:
    constexpr gnu_debug::_Safe_iterator<_Iterator, _Sequence, 
    _Category>::reference gnu_debug::_Safe_iterator<_Iterator, _Sequence, 
    _Category>::operator*() const [with _Iterator = gnu_cxx::
    normal_iterator<int*, std::vector<int, std::allocator<int> > >; 
    _Sequence = std::debug::vector<int>; _Category = 
    std::forward_iterator_tag; reference = int&]

Error: attempt to dereference a singular iterator.

Objects involved in the operation:
    iterator "this" @ (address) {
      type = gnu_cxx::normal_iterator<int*, std::vector<int, std::allocator<int> > > (mutable iterator);
      state = singular;
      references sequence with type 'std::debug::vector<int, std::allocator<int> >' @ (address)
    }
```

Exit code: 3221226505 (0xC0000409)
