```output
C:/msys64/ucrt64/include/c++/15.2.0/debug/safe_iterator.h:713:
In function:
    constexpr gnu_debug::_Safe_iterator<_Iterator, _Sequence, 
    std::bidirectional_iterator_tag>& gnu_debug::_Safe_iterator<_Iterator, 
    _Sequence, std::bidirectional_iterator_tag>::operator--() [with 
    _Iterator = std::_Rb_tree_const_iterator<int>; _Sequence = std::
    debug::set<int>]

Error: attempt to decrement a dereferenceable (start-of-sequence) iterator.

Objects involved in the operation:
    iterator "this" @ (address) {
      type = std::_Rb_tree_const_iterator<int> (constant iterator);
      state = dereferenceable (start-of-sequence);
      references sequence with type 'std::debug::set<int, std::less<int>, std::allocator<int> >' @ (address)
    }
```

Exit code: 3221226505 (0xC0000409)
