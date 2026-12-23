```output
C:/msys64/ucrt64/include/c++/15.2.0/debug/safe_iterator.h:352:
In function:
    constexpr gnu_debug::_Safe_iterator<_Iterator, _Sequence, 
    _Category>::reference gnu_debug::_Safe_iterator<_Iterator, _Sequence, 
    _Category>::operator*() const [with _Iterator = 
    std::_Rb_tree_const_iterator<int>; _Sequence = std::debug::set<int>; 
    _Category = std::forward_iterator_tag; reference = const int&]

Error: attempt to dereference a past-the-end iterator.

Objects involved in the operation:
    iterator "this" @ (address) {
      type = std::_Rb_tree_const_iterator<int> (constant iterator);
      state = past-the-end;
      references sequence with type 'std::debug::set<int, std::less<int>, std::allocator<int> >' @ (address)
    }
```

Exit code: 3221226505 (0xC0000409)
