```output
cout-ternary.cpp: In function 'int main()':
cout-ternary.cpp:6:38: error: no match for 'operator==' (operand types are 'std::basic_ostream<char>' and 'int')
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~ ^~ ~
      |                                 |       |
      |                                 |       int
      |                                 std::basic_ostream<char>
cout-ternary.cpp:6:38: note: there are 63 candidates
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/regex:70,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:184,
                 from cout-ternary.cpp:2:
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1296:5: note: candidate 1: 'template<class _Bi_iter, class _Ch_traits, class _Ch_alloc> bool std::__cxx11::operator==(const sub_match<_BiIter>&, __sub_match_string<_Bi_iter, _Ch_traits, _Ch_alloc>&)' (reversed)
 1296 |     operator==(const sub_match<_Bi_iter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1296:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::__cxx11::sub_match<_BiIter>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1463:5: note: candidate 2: 'template<class _Bi_iter> bool std::__cxx11::operator==(const sub_match<_BiIter>&, const typename std::iterator_traits<_Iter>::value_type*)' (reversed)
 1463 |     operator==(const sub_match<_Bi_iter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1463:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::__cxx11::sub_match<_BiIter>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1635:5: note: candidate 3: 'template<class _Bi_iter> bool std::__cxx11::operator==(const sub_match<_BiIter>&, const typename std::iterator_traits<_Iter>::value_type&)' (reversed)
 1635 |     operator==(const sub_match<_Bi_iter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1635:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::__cxx11::sub_match<_BiIter>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:64,
                 from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:62,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:53:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_pair.h:1031:5: note: candidate 4: 'template<class _T1, class _T2, class _U1, class _U2> constexpr bool std::operator==(const pair<_T1, _T2>&, const pair<_U1, _U2>&) requires requires{{std::operator==::__x->first == std::operator==::__y->first} -> decltype(auto) [requires std::__detail::__boolean_testable<<placeholder>, >];{std::operator==::__x->second == std::operator==::__y->second} -> decltype(auto) [requires std::__detail::__boolean_testable<<placeholder>, >];}' (reversed)
 1031 |     operator==(const pair<_T1, _T2>& __x, const pair<_U1, _U2>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_pair.h:1031:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::pair<_T1, _T2>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:67:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:529:5: note: candidate 5: 'template<class _IteratorL, class _IteratorR> constexpr bool std::operator==(const reverse_iterator<_IteratorL>&, const reverse_iterator<_IteratorR>&) requires requires{{std::operator==::__x->base() == std::operator==::__y->base()} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];}' (reversed)
  529 |     operator==(const reverse_iterator<_IteratorL>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:529:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::reverse_iterator<_IteratorL>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1662:5: note: candidate 6: 'template<class _IteratorL, class _IteratorR> constexpr bool std::operator==(const move_iterator<_IteratorL>&, const move_iterator<_IteratorR>&) requires requires{{std::operator==::__x->base() == std::operator==::__y->base()} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];}' (reversed)
 1662 |     operator==(const move_iterator<_IteratorL>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1662:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::move_iterator<_IteratorL>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/string:45,
                 from C:/msys64/ucrt64/include/c++/15.2.0/bitset:54,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:54:
C:/msys64/ucrt64/include/c++/15.2.0/bits/allocator.h:242:5: note: candidate 7: 'template<class _T1, class _T2> constexpr bool std::operator==(const allocator<_CharT>&, const allocator<_T2>&)' (reversed)
  242 |     operator==(const allocator<_T1>&, const allocator<_T2>&)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/allocator.h:242:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::allocator<_CharT>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:51,
                 from C:/msys64/ucrt64/include/c++/15.2.0/string:56:
C:/msys64/ucrt64/include/c++/15.2.0/string_view:616:5: note: candidate 8: 'template<class _CharT, class _Traits> constexpr bool std::operator==(basic_string_view<_CharT, _Traits>, type_identity_t<basic_string_view<_CharT, _Traits> >)' (reversed)
  616 |     operator==(basic_string_view<_CharT, _Traits> __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/string_view:616:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'std::basic_string_view<_CharT, _Traits>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4062:5: note: candidate 9: 'template<class _CharT, class _Traits, class _Alloc> constexpr bool std::operator==(const __cxx11::basic_string<_CharT, _Traits, _Alloc>&, const _CharT*)' (reversed)
 4062 |     operator==(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4062:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::__cxx11::basic_string<_CharT, _Traits, _Alloc>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/uses_allocator_args.h:41,
                 from C:/msys64/ucrt64/include/c++/15.2.0/bits/memory_resource.h:43,
                 from C:/msys64/ucrt64/include/c++/15.2.0/string:72:
C:/msys64/ucrt64/include/c++/15.2.0/tuple:2532:5: note: candidate 10: 'template<class ... _Tps, class ... _Ups>  requires  sizeof ... (_Tps ...) == sizeof ... (_Ups ...) && ((requires(const _Tps& __t, const _Ups& __u) {{__t == __u} -> decltype(auto) [requires std::__detail::__boolean_testable<<placeholder>, >];} && ...)) constexpr bool std::operator==(const tuple<_UTypes ...>&, const tuple<_Elements ...>&)' (reversed)
 2532 |     operator== [[nodiscard]] (const tuple<_Tps...>& __t,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/tuple:2532:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::tuple<_UTypes ...>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/functional:61,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:55:
C:/msys64/ucrt64/include/c++/15.2.0/bits/std_function.h:747:5: note: candidate 11: 'template<class _Res, class ... _Args> bool std::operator==(const function<_Res(_ArgTypes ...)>&, nullptr_t)' (reversed)
  747 |     operator==(const function<_Res(_Args...)>& __f, nullptr_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/std_function.h:747:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::function<_Res(_ArgTypes ...)>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/memory:80,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:58:
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:846:5: note: candidate 12: 'template<class _Tp, class _Dp, class _Up, class _Ep> bool std::operator==(const unique_ptr<_Tp, _Dp>&, const unique_ptr<_Up, _Ep>&)' (reversed)
  846 |     operator==(const unique_ptr<_Tp, _Dp>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:846:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::unique_ptr<_Tp, _Dp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:854:5: note: candidate 13: 'template<class _Tp, class _Dp> bool std::operator==(const unique_ptr<_Tp, _Dp>&, nullptr_t)' (reversed)
  854 |     operator==(const unique_ptr<_Tp, _Dp>& __x, nullptr_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:854:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::unique_ptr<_Tp, _Dp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:53,
                 from C:/msys64/ucrt64/include/c++/15.2.0/memory:82:
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1803:5: note: candidate 14: 'template<class _Tp1, class _Tp2, __gnu_cxx::_Lock_policy _Lp> bool std::operator==(const __shared_ptr<_Tp1, _Lp>&, const __shared_ptr<_Tp2, _Lp>&)' (reversed)
 1803 |     operator==(const __shared_ptr<_Tp1, _Lp>& __a,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1803:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::__shared_ptr<_Tp1, _Lp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1809:5: note: candidate 15: 'template<class _Tp, __gnu_cxx::_Lock_policy _Lp> bool std::operator==(const __shared_ptr<_Tp, _Lp>&, nullptr_t)' (reversed)
 1809 |     operator==(const __shared_ptr<_Tp, _Lp>& __a, nullptr_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1809:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::__shared_ptr<_Tp, _Lp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:554:5: note: candidate 16: 'template<class _Tp, class _Up> bool std::operator==(const shared_ptr<_Tp>&, const shared_ptr<_Tp>&)' (reversed)
  554 |     operator==(const shared_ptr<_Tp>& __a, const shared_ptr<_Up>& __b) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:554:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::shared_ptr<_Tp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:560:5: note: candidate 17: 'template<class _Tp> bool std::operator==(const shared_ptr<_Tp>&, nullptr_t)' (reversed)
  560 |     operator==(const shared_ptr<_Tp>& __a, nullptr_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:560:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::shared_ptr<_Tp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:69:
C:/msys64/ucrt64/include/c++/15.2.0/scoped_allocator:510:5: note: candidate 18: 'template<class _OutA1, class _OutA2, class ... _InA> bool std::operator==(const scoped_allocator_adaptor<_OutA1, _InA ...>&, const scoped_allocator_adaptor<_InnerHead, _InnerTail ...>&)' (reversed)
  510 |     operator==(const scoped_allocator_adaptor<_OutA1, _InA...>& __a,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/scoped_allocator:510:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::scoped_allocator_adaptor<_OutA1, _InA ...>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:81:
C:/msys64/ucrt64/include/c++/15.2.0/optional:1518:5: note: candidate 19: 'template<class _Tp> constexpr bool std::operator==(const optional<_Tp>&, nullopt_t)' (reversed)
 1518 |     operator==(const optional<_Tp>& __lhs, nullopt_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1518:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::optional<_Tp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:141:
C:/msys64/ucrt64/include/c++/15.2.0/complex:511:5: note: candidate 20: 'template<class _Tp> constexpr bool std::operator==(const complex<_Tp>&, const _Tp&)' (reversed)
  511 |     operator==(const complex<_Tp>& __x, const _Tp& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/complex:511:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::complex<_Tp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/ios_base.h:48,
                 from C:/msys64/ucrt64/include/c++/15.2.0/streambuf:45,
                 from C:/msys64/ucrt64/include/c++/15.2.0/bits/streambuf_iterator.h:37,
                 from C:/msys64/ucrt64/include/c++/15.2.0/iterator:68,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:56:
C:/msys64/ucrt64/include/c++/15.2.0/system_error:467:3: note: candidate 21: 'bool std::operator==(const error_code&, const error_condition&)' (reversed)
  467 |   operator==(const error_code& __lhs, const error_condition& __rhs) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:467:32: note: no known conversion for argument 1 from 'int' to 'const std::error_code&'
  467 |   operator==(const error_code& __lhs, const error_condition& __rhs) noexcept
      |              ~~~~~~~~~~~~~~~~~~^~~~~
cout-ternary.cpp:6:38: note: candidate 22: 'operator==(int, int)' (built-in)
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~^~~~
cout-ternary.cpp:6:38: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'int'
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1125:5: note: candidate 23: 'template<class _BiIter> bool std::__cxx11::operator==(const sub_match<_BiIter>&, const sub_match<_BiIter>&)'
 1125 |     operator==(const sub_match<_BiIter>& __lhs, const sub_match<_BiIter>& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1125:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::sub_match<_BiIter>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:2208:5: note: candidate 24: 'template<class _Bi_iter, class _Alloc> bool std::__cxx11::operator==(const match_results<_BiIter, _Alloc>&, const match_results<_BiIter, _Alloc>&)'
 2208 |     operator==(const match_results<_Bi_iter, _Alloc>& __m1,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:2208:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::match_results<_BiIter, _Alloc>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:588:5: note: candidate 25: 'template<class _Iterator> constexpr bool std::operator==(const reverse_iterator<_IteratorL>&, const reverse_iterator<_IteratorL>&) requires requires{{std::operator==::__x->base() == std::operator==::__y->base()} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];}'
  588 |     operator==(const reverse_iterator<_Iterator>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:588:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::reverse_iterator<_IteratorL>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1732:5: note: candidate 26: 'template<class _Iterator> constexpr bool std::operator==(const move_iterator<_IteratorL>&, const move_iterator<_IteratorL>&)'
 1732 |     operator==(const move_iterator<_Iterator>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1732:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::move_iterator<_IteratorL>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/char_traits.h:44,
                 from C:/msys64/ucrt64/include/c++/15.2.0/string:44:
C:/msys64/ucrt64/include/c++/15.2.0/bits/postypes.h:197:5: note: candidate 27: 'template<class _StateT> bool std::operator==(const fpos<_StateT>&, const fpos<_StateT>&)'
  197 |     operator==(const fpos<_StateT>& __lhs, const fpos<_StateT>& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/postypes.h:197:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::fpos<_StateT>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4045:5: note: candidate 28: 'template<class _CharT, class _Traits, class _Alloc> constexpr bool std::operator==(const __cxx11::basic_string<_CharT, _Traits, _Alloc>&, const __cxx11::basic_string<_CharT, _Traits, _Alloc>&)'
 4045 |     operator==(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4045:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::basic_string<_CharT, _Traits, _Alloc>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/unordered_map:43,
                 from C:/msys64/ucrt64/include/c++/15.2.0/functional:65:
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_map.h:2376:5: note: candidate 29: 'template<class _Key1, class _Tp1, class _Hash1, class _Pred1, class _Alloc1> bool std::operator==(const unordered_map<_Key1, _Tp1, _Hash1, _Pred1, _Alloc1>&, const unordered_map<_Key1, _Tp1, _Hash1, _Pred1, _Alloc1>&)'
 2376 |     operator==(const unordered_map<_Key, _Tp, _Hash, _Pred, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_map.h:2376:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::unordered_map<_Key1, _Tp1, _Hash1, _Pred1, _Alloc1>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_map.h:2390:5: note: candidate 30: 'template<class _Key1, class _Tp1, class _Hash1, class _Pred1, class _Alloc1> bool std::operator==(const unordered_multimap<_Key1, _Tp1, _Hash1, _Pred1, _Alloc1>&, const unordered_multimap<_Key1, _Tp1, _Hash1, _Pred1, _Alloc1>&)'
 2390 |     operator==(const unordered_multimap<_Key, _Tp, _Hash, _Pred, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_map.h:2390:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::unordered_multimap<_Key1, _Tp1, _Hash1, _Pred1, _Alloc1>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/vector:68,
                 from C:/msys64/ucrt64/include/c++/15.2.0/functional:66:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_vector.h:2338:5: note: candidate 31: 'template<class _Tp, class _Alloc> constexpr bool std::operator==(const vector<_Tp, _Alloc>&, const vector<_Tp, _Alloc>&)'
 2338 |     operator==(const vector<_Tp, _Alloc>& __x, const vector<_Tp, _Alloc>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_vector.h:2338:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::vector<_Tp, _Alloc>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/functional:67:
C:/msys64/ucrt64/include/c++/15.2.0/array:305:5: note: candidate 32: 'template<class _Tp, long long unsigned int _Nm> constexpr bool std::operator==(const array<_Tp, _Nm>&, const array<_Tp, _Nm>&)'
  305 |     operator==(const array<_Tp, _Nm>& __one, const array<_Tp, _Nm>& __two)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/array:305:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::array<_Tp, _Nm>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/streambuf_iterator.h:236:5: note: candidate 33: 'template<class _CharT, class _Traits> bool std::operator==(const istreambuf_iterator<_CharT, _Traits>&, const istreambuf_iterator<_CharT, _Traits>&)'
  236 |     operator==(const istreambuf_iterator<_CharT, _Traits>& __a,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/streambuf_iterator.h:236:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::istreambuf_iterator<_CharT, _Traits>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1456:5: note: candidate 34: 'template<class _Tp, class _Up> constexpr std::__optional_eq_t<_Tp, _Up> std::operator==(const optional<_Tp>&, const optional<_Up>&)'
 1456 |     operator==(const optional<_Tp>& __lhs, const optional<_Up>& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1456:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::optional<_Tp>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1596:5: note: candidate 35: 'template<class _Tp, class _Up>  requires !(__is_optional_v<_Up>) constexpr std::__optional_eq_t<_Tp, _Up> std::operator==(const optional<_Tp>&, const _Up&)'
 1596 |     operator== [[nodiscard]] (const optional<_Tp>& __lhs, const _Up& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1596:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::optional<_Tp>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1603:5: note: candidate 36: 'template<class _Tp, class _Up>  requires !(__is_optional_v<_Tp>) constexpr std::__optional_eq_t<_Tp, _Up> std::operator==(const _Tp&, const optional<_Up>&)'
 1603 |     operator== [[nodiscard]] (const _Tp& __lhs, const optional<_Up>& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1603:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::optional<_Up>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:82:
C:/msys64/ucrt64/include/c++/15.2.0/variant:1265:5: note: candidate 37: 'template<class ... _Types>  requires (requires(const _Types& __t) {{__t == __t} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];} && ...) constexpr bool std::operator==(const variant<_Types ...>&, const variant<_Types ...>&)'
 1265 |     operator== [[nodiscard]] (const variant<_Types...>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/variant:1265:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::variant<_Types ...>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/complex:506:5: note: candidate 38: 'template<class _Tp> constexpr bool std::operator==(const complex<_Tp>&, const complex<_Tp>&)'
  506 |     operator==(const complex<_Tp>& __x, const complex<_Tp>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/complex:506:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::complex<_Tp>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/deque:68,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:142:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_deque.h:2410:5: note: candidate 39: 'template<class _Tp, class _Alloc> bool std::operator==(const deque<_Tp, _Alloc>&, const deque<_Tp, _Alloc>&)'
 2410 |     operator==(const deque<_Tp, _Alloc>& __x, const deque<_Tp, _Alloc>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_deque.h:2410:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::deque<_Tp, _Alloc>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/list:67,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:153:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_list.h:2620:5: note: candidate 40: 'template<class _Tp, class _Alloc> bool std::operator==(const __cxx11::list<_Tp, _Alloc>&, const __cxx11::list<_Tp, _Alloc>&)'
 2620 |     operator==(const list<_Tp, _Alloc>& __x, const list<_Tp, _Alloc>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_list.h:2620:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::list<_Tp, _Alloc>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/map:65,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:155:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_map.h:1571:5: note: candidate 41: 'template<class _Key, class _Tp, class _Compare, class _Alloc> bool std::operator==(const map<_Key, _Tp, _Compare, _Allocator>&, const map<_Key, _Tp, _Compare, _Allocator>&)'
 1571 |     operator==(const map<_Key, _Tp, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_map.h:1571:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::map<_Key, _Tp, _Compare, _Allocator>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/map:66:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multimap.h:1194:5: note: candidate 42: 'template<class _Key, class _Tp, class _Compare, class _Alloc> bool std::operator==(const multimap<_Key, _Tp, _Compare, _Allocator>&, const multimap<_Key, _Tp, _Compare, _Allocator>&)'
 1194 |     operator==(const multimap<_Key, _Tp, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multimap.h:1194:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::multimap<_Key, _Tp, _Compare, _Allocator>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/queue:72,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:160:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_queue.h:434:5: note: candidate 43: 'template<class _Tp, class _Seq> bool std::operator==(const queue<_Tp, _Sequence>&, const queue<_Tp, _Sequence>&)'
  434 |     operator==(const queue<_Tp, _Seq>& __x, const queue<_Tp, _Seq>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_queue.h:434:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::queue<_Tp, _Sequence>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/set:65,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:161:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_set.h:1042:5: note: candidate 44: 'template<class _Key, class _Compare, class _Alloc> bool std::operator==(const set<_Key, _Compare, _Allocator>&, const set<_Key, _Compare, _Allocator>&)'
 1042 |     operator==(const set<_Key, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_set.h:1042:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::set<_Key, _Compare, _Allocator>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/set:66:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multiset.h:1025:5: note: candidate 45: 'template<class _Key, class _Compare, class _Alloc> bool std::operator==(const multiset<_Key, _Compare, _Allocator>&, const multiset<_Key, _Compare, _Allocator>&)'
 1025 |     operator==(const multiset<_Key, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multiset.h:1025:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::multiset<_Key, _Compare, _Allocator>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/stack:69,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:163:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_stack.h:409:5: note: candidate 46: 'template<class _Tp, class _Seq> bool std::operator==(const stack<_Tp, _Sequence>&, const stack<_Tp, _Sequence>&)'
  409 |     operator==(const stack<_Tp, _Seq>& __x, const stack<_Tp, _Seq>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_stack.h:409:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::stack<_Tp, _Sequence>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/valarray:607,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:169:
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: candidate 47: 'template<class _Dom1, class _Dom2> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_Expr, std::_Expr, _Dom1, _Dom2>, typename std::__fun<std::__equal_to, typename _Dom1::value_type>::result_type> std::operator==(const _Expr<_Dom1, typename _Dom1::value_type>&, const _Expr<_Dom2, typename _Dom2::value_type>&)'
  419 |     _DEFINE_EXPR_BINARY_OPERATOR(==, struct std::__equal_to)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::_Expr<_Dom1, typename _Dom1::value_type>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: candidate 48: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_Expr, std::_Constant, _Dom, typename _Dom::value_type>, typename std::__fun<std::__equal_to, typename _Dom1::value_type>::result_type> std::operator==(const _Expr<_Dom1, typename _Dom1::value_type>&, const typename _Dom::value_type&)'
  419 |     _DEFINE_EXPR_BINARY_OPERATOR(==, struct std::__equal_to)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::_Expr<_Dom1, typename _Dom1::value_type>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: candidate 49: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_Constant, std::_Expr, typename _Dom::value_type, _Dom>, typename std::__fun<std::__equal_to, typename _Dom1::value_type>::result_type> std::operator==(const typename _Dom::value_type&, const _Expr<_Dom1, typename _Dom1::value_type>&)'
  419 |     _DEFINE_EXPR_BINARY_OPERATOR(==, struct std::__equal_to)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::_Expr<_Dom1, typename _Dom1::value_type>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: candidate 50: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_Expr, std::_ValArray, _Dom, typename _Dom::value_type>, typename std::__fun<std::__equal_to, typename _Dom1::value_type>::result_type> std::operator==(const _Expr<_Dom1, typename _Dom1::value_type>&, const valarray<typename _Dom::value_type>&)'
  419 |     _DEFINE_EXPR_BINARY_OPERATOR(==, struct std::__equal_to)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::_Expr<_Dom1, typename _Dom1::value_type>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: candidate 51: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_ValArray, std::_Expr, typename _Dom::value_type, _Dom>, typename std::__fun<std::__equal_to, typename _Dom1::value_type>::result_type> std::operator==(const valarray<typename _Dom::value_type>&, const _Expr<_Dom1, typename _Dom1::value_type>&)'
  419 |     _DEFINE_EXPR_BINARY_OPERATOR(==, struct std::__equal_to)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:419:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::_Expr<_Dom1, typename _Dom1::value_type>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1210:1: note: candidate 52: 'template<class _Tp> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_ValArray, std::_ValArray, _Tp, _Tp>, typename std::__fun<std::__equal_to, _Tp>::result_type> std::operator==(const valarray<_Tp>&, const valarray<_Tp>&)'
 1210 | _DEFINE_BINARY_OPERATOR(==, __equal_to)
      | ^~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1210:1: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::valarray<_Tp>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1210:1: note: candidate 53: 'template<class _Tp> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_ValArray, std::_Constant, _Tp, _Tp>, typename std::__fun<std::__equal_to, _Tp>::result_type> std::operator==(const valarray<_Tp>&, const typename valarray<_Tp>::value_type&)'
 1210 | _DEFINE_BINARY_OPERATOR(==, __equal_to)
      | ^~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1210:1: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::valarray<_Tp>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1210:1: note: candidate 54: 'template<class _Tp> std::_Expr<std::__detail::_BinClos<std::__equal_to, std::_Constant, std::_ValArray, _Tp, _Tp>, typename std::__fun<std::__equal_to, _Tp>::result_type> std::operator==(const typename valarray<_Tp>::value_type&, const valarray<_Tp>&)'
 1210 | _DEFINE_BINARY_OPERATOR(==, __equal_to)
      | ^~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1210:1: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   mismatched types 'const std::valarray<_Tp>' and 'int'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/forward_list:44,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:178:
C:/msys64/ucrt64/include/c++/15.2.0/bits/forward_list.tcc:389:5: note: candidate 55: 'template<class _Tp, class _Alloc> bool std::operator==(const forward_list<_Tp, _Alloc>&, const forward_list<_Tp, _Alloc>&)'
  389 |     operator==(const forward_list<_Tp, _Alloc>& __lx,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/forward_list.tcc:389:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::forward_list<_Tp, _Alloc>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/random:52,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:182:
C:/msys64/ucrt64/include/c++/15.2.0/bits/random.tcc:1908:5: note: candidate 56: 'template<class _RealType1> bool std::operator==(const normal_distribution<_RealType>&, const normal_distribution<_RealType>&)'
 1908 |     operator==(const std::normal_distribution<_RealType>& __d1,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/random.tcc:1908:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::normal_distribution<_RealType>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/unordered_set:43,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:192:
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_set.h:2036:5: note: candidate 57: 'template<class _Value1, class _Hash1, class _Pred1, class _Alloc1> bool std::operator==(const unordered_set<_Value1, _Hash1, _Pred1, _Alloc1>&, const unordered_set<_Value1, _Hash1, _Pred1, _Alloc1>&)'
 2036 |     operator==(const unordered_set<_Value, _Hash, _Pred, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_set.h:2036:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::unordered_set<_Value1, _Hash1, _Pred1, _Alloc1>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_set.h:2050:5: note: candidate 58: 'template<class _Value1, class _Hash1, class _Pred1, class _Alloc1> bool std::operator==(const unordered_multiset<_Value1, _Hash1, _Pred1, _Alloc1>&, const unordered_multiset<_Value1, _Hash1, _Pred1, _Alloc1>&)'
 2050 |     operator==(const unordered_multiset<_Value, _Hash, _Pred, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unordered_set.h:2050:5: note: template argument deduction/substitution failed:
cout-ternary.cpp:6:41: note:   'std::basic_ostream<char>' is not derived from 'const std::unordered_multiset<_Value1, _Hash1, _Pred1, _Alloc1>'
    6 |     cout << n << " new message" << n == 1 ? "" : "s";
      |                                         ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:96:
C:/msys64/ucrt64/include/c++/15.2.0/coroutine:153:3: note: candidate 59: 'constexpr bool std::__n4861::operator==(coroutine_handle<void>, coroutine_handle<void>)'
  153 |   operator==(coroutine_handle<> __a, coroutine_handle<> __b) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/coroutine:153:33: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'std::__n4861::coroutine_handle<void>'
  153 |   operator==(coroutine_handle<> __a, coroutine_handle<> __b) noexcept
      |              ~~~~~~~~~~~~~~~~~~~^~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:451:3: note: candidate 60: 'bool std::operator==(const error_code&, const error_code&)'
  451 |   operator==(const error_code& __lhs, const error_code& __rhs) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:451:32: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'const std::error_code&'
  451 |   operator==(const error_code& __lhs, const error_code& __rhs) noexcept
      |              ~~~~~~~~~~~~~~~~~~^~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:482:3: note: candidate 61: 'bool std::operator==(const error_condition&, const error_condition&)'
  482 |   operator==(const error_condition& __lhs,
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:482:37: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'const std::error_condition&'
  482 |   operator==(const error_condition& __lhs,
      |              ~~~~~~~~~~~~~~~~~~~~~~~^~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/variant:48:
C:/msys64/ucrt64/include/c++/15.2.0/bits/monostate.h:47:18: note: candidate 62: 'constexpr bool std::operator==(monostate, monostate)'
   47 |   constexpr bool operator==(monostate, monostate) noexcept { return true; }
      |                  ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/monostate.h:47:29: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'std::monostate'
   47 |   constexpr bool operator==(monostate, monostate) noexcept { return true; }
      |                             ^~~~~~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/stop_token:40,
                 from C:/msys64/ucrt64/include/c++/15.2.0/condition_variable:51,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:177:
C:/msys64/ucrt64/include/c++/15.2.0/bits/std_thread.h:335:3: note: candidate 63: 'bool std::operator==(thread::id, thread::id)'
  335 |   operator==(thread::id __x, thread::id __y) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/std_thread.h:335:25: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'std::thread::id'
  335 |   operator==(thread::id __x, thread::id __y) noexcept
      |              ~~~~~~~~~~~^~~
```
