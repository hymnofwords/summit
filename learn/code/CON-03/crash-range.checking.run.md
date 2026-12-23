```output
C:/msys64/ucrt64/include/c++/15.2.0/debug/vector:523:
In function:
    constexpr std::debug::vector<_Tp, _Allocator>::reference std::
    debug::vector<_Tp, _Allocator>::operator[](size_type) [with _Tp = int; 
    _Allocator = std::allocator<int>; reference = int&; size_type = long 
    long unsigned int]

Error: attempt to subscript container with out-of-bounds index 3, but 
container only holds 3 elements.

Objects involved in the operation:
    sequence "this" @ (address) {
      type = std::debug::vector<int, std::allocator<int> >;
    }
```

Exit code: 3221226505 (0xC0000409)
