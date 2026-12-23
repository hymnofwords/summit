```output
shown.cpp: In function 'int main()':
shown.cpp:7:15: error: no match for 'operator<' (operand types are 'std::basic_ostream<char>' and 'int')
    7 |     cout << a < b;
      |     ~~~~~~~~~ ^ ~
      |          |      |
      |          |      int
      |          std::basic_ostream<char>
shown.cpp:7:15: note: there are 59 candidates
    7 |     cout << a < b;
      |     ~~~~~~~~~~^~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/regex:70,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:184,
                 from shown.cpp:2:
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1310:5: note: candidate 1: 'template<class _Bi_iter, class _Ch_traits, class _Alloc> auto std::__cxx11::operator<=>(const sub_match<_BiIter>&, __sub_match_string<_Bi_iter, _Ch_traits, _Ch_alloc>&)' (reversed)
 1310 |     operator<=>(const sub_match<_Bi_iter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1310:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::__cxx11::sub_match<_BiIter>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1478:5: note: candidate 2: 'template<class _Bi_iter> auto std::__cxx11::operator<=>(const sub_match<_BiIter>&, const typename std::iterator_traits<_Iter>::value_type*)' (reversed)
 1478 |     operator<=>(const sub_match<_Bi_iter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1478:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::__cxx11::sub_match<_BiIter>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1651:5: note: candidate 3: 'template<class _Bi_iter> auto std::__cxx11::operator<=>(const sub_match<_BiIter>&, const typename std::iterator_traits<_Iter>::value_type&)' (reversed)
 1651 |     operator<=>(const sub_match<_Bi_iter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1651:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::__cxx11::sub_match<_BiIter>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:64,
                 from C:/msys64/ucrt64/include/c++/15.2.0/algorithm:62,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:53:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_pair.h:1049:5: note: candidate 4: 'template<class _T1, class _T2, class _U1, class _U2> constexpr std::common_comparison_category_t<decltype (std::__detail::__synth3way(declval<_T1&>(), declval<_U1&>())), decltype (std::__detail::__synth3way(declval<_T2&>(), declval<_U2&>()))> std::operator<=>(const pair<_T1, _T2>&, const pair<_U1, _U2>&)' (reversed)
 1049 |     operator<=>(const pair<_T1, _T2>& __x, const pair<_U1, _U2>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_pair.h:1049:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::pair<_T1, _T2>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_algobase.h:67:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:578:5: note: candidate 5: 'template<class _IteratorL, class _IteratorR>  requires  three_way_comparable_with<_IteratorR, _IteratorL, std::partial_ordering> constexpr std::compare_three_way_result_t<_IteratorL, _IteratorR> std::operator<=>(const reverse_iterator<_IteratorL>&, const reverse_iterator<_IteratorR>&)' (reversed)
  578 |     operator<=>(const reverse_iterator<_IteratorL>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:578:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::reverse_iterator<_IteratorL>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1674:5: note: candidate 6: 'template<class _IteratorL, class _IteratorR>  requires  three_way_comparable_with<_IteratorR, _IteratorL, std::partial_ordering> constexpr std::compare_three_way_result_t<_IteratorL, _IteratorR> std::operator<=>(const move_iterator<_IteratorL>&, const move_iterator<_IteratorR>&)' (reversed)
 1674 |     operator<=>(const move_iterator<_IteratorL>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1674:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::move_iterator<_IteratorL>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:51,
                 from C:/msys64/ucrt64/include/c++/15.2.0/string:56,
                 from C:/msys64/ucrt64/include/c++/15.2.0/bitset:54,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:54:
C:/msys64/ucrt64/include/c++/15.2.0/string_view:624:5: note: candidate 7: 'template<class _CharT, class _Traits> constexpr decltype (__char_traits_cmp_cat<_Traits>(0)) std::operator<=>(basic_string_view<_CharT, _Traits>, __type_identity_t<basic_string_view<_CharT, _Traits> >)' (reversed)
  624 |     operator<=>(basic_string_view<_CharT, _Traits> __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/string_view:624:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'std::basic_string_view<_CharT, _Traits>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4095:5: note: candidate 8: 'template<class _CharT, class _Traits, class _Alloc> constexpr decltype (__char_traits_cmp_cat<_Traits>(0)) std::operator<=>(const __cxx11::basic_string<_CharT, _Traits, _Alloc>&, const _CharT*)' (reversed)
 4095 |     operator<=>(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4095:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::__cxx11::basic_string<_CharT, _Traits, _Alloc>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/uses_allocator_args.h:41,
                 from C:/msys64/ucrt64/include/c++/15.2.0/bits/memory_resource.h:43,
                 from C:/msys64/ucrt64/include/c++/15.2.0/string:72:
C:/msys64/ucrt64/include/c++/15.2.0/tuple:2568:5: note: candidate 9: 'template<class ... _Tps, class ... _Ups>  requires  sizeof ... (_Tps ...) == sizeof ... (_Ups ...) && ((requires{decltype(std::__detail::__synth3way((declval<_Tps&>)(), (declval<_Ups&>)()));} && ...)) constexpr std::common_comparison_category_t<decltype (std::__detail::__synth3way(declval<_Tps&>(), declval<_Ups&>()))...> std::operator<=>(const tuple<_UTypes ...>&, const tuple<_Elements ...>&)' (reversed)
 2568 |     operator<=> [[nodiscard]] (const tuple<_Tps...>& __t,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/tuple:2568:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::tuple<_UTypes ...>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/memory:80,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:58:
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:1005:5: note: candidate 10: 'template<class _Tp, class _Dp, class _Up, class _Ep>  requires  three_way_comparable_with<typename std::unique_ptr<_Tp, _Dp>::pointer, typename std::unique_ptr<_Up, _Ep>::pointer, std::partial_ordering> std::compare_three_way_result_t<typename std::unique_ptr<_Tp, _Dp>::pointer, typename std::unique_ptr<_Up, _Ep>::pointer> std::operator<=>(const unique_ptr<_Tp, _Dp>&, const unique_ptr<_Up, _Ep>&)' (reversed)
 1005 |     operator<=>(const unique_ptr<_Tp, _Dp>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:1005:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::unique_ptr<_Tp, _Dp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:1014:5: note: candidate 11: 'template<class _Tp, class _Dp>  requires  three_way_comparable<typename std::unique_ptr<_Tp, _Dp>::pointer, std::partial_ordering> std::compare_three_way_result_t<typename std::unique_ptr<_Tp, _Dp>::pointer> std::operator<=>(const unique_ptr<_Tp, _Dp>&, nullptr_t)' (reversed)
 1014 |     operator<=>(const unique_ptr<_Tp, _Dp>& __x, nullptr_t)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:1014:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::unique_ptr<_Tp, _Dp>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:53,
                 from C:/msys64/ucrt64/include/c++/15.2.0/memory:82:
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1815:5: note: candidate 12: 'template<class _Tp, class _Up, __gnu_cxx::_Lock_policy _Lp> std::strong_ordering std::operator<=>(const __shared_ptr<_Tp1, _Lp>&, const __shared_ptr<_Tp2, _Lp>&)' (reversed)
 1815 |     operator<=>(const __shared_ptr<_Tp, _Lp>& __a,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1815:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::__shared_ptr<_Tp1, _Lp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1821:5: note: candidate 13: 'template<class _Tp, __gnu_cxx::_Lock_policy _Lp> std::strong_ordering std::operator<=>(const __shared_ptr<_Tp, _Lp>&, nullptr_t)' (reversed)
 1821 |     operator<=>(const __shared_ptr<_Tp, _Lp>& __a, nullptr_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr_base.h:1821:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::__shared_ptr<_Tp, _Lp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:566:5: note: candidate 14: 'template<class _Tp, class _Up> std::strong_ordering std::operator<=>(const shared_ptr<_Tp>&, const shared_ptr<_Tp>&)' (reversed)
  566 |     operator<=>(const shared_ptr<_Tp>& __a,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:566:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::shared_ptr<_Tp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:572:5: note: candidate 15: 'template<class _Tp> std::strong_ordering std::operator<=>(const shared_ptr<_Tp>&, nullptr_t)' (reversed)
  572 |     operator<=>(const shared_ptr<_Tp>& __a, nullptr_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/shared_ptr.h:572:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::shared_ptr<_Tp>' and 'int'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:81:
C:/msys64/ucrt64/include/c++/15.2.0/optional:1508:5: note: candidate 16: 'template<class _Tp, class _Up>  requires  three_way_comparable_with<_Up, _Tp, std::partial_ordering> constexpr std::compare_three_way_result_t<_IteratorL, _IteratorR> std::operator<=>(const optional<_Tp>&, const optional<_Up>&)' (reversed)
 1508 |     operator<=>(const optional<_Tp>& __x, const optional<_Up>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1508:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::optional<_Tp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1525:5: note: candidate 17: 'template<class _Tp> constexpr std::strong_ordering std::operator<=>(const optional<_Tp>&, nullopt_t)' (reversed)
 1525 |     operator<=>(const optional<_Tp>& __x, nullopt_t) noexcept
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1525:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::optional<_Tp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1691:5: note: candidate 18: 'template<class _Tp, class _Up>  requires !(__is_derived_from_optional<_Up>) && requires{typename std::__detail::__cmp3way_res_impl<_Tp, _Up>::type;} && (three_way_comparable_with<_Tp, _Up, std::partial_ordering>) constexpr std::compare_three_way_result_t<_IteratorL, _IteratorR> std::operator<=>(const optional<_Tp>&, const _Up&)' (reversed)
 1691 |     operator<=> [[nodiscard]] (const optional<_Tp>& __x, const _Up& __v)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1691:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::optional<_Tp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1138:5: note: candidate 19: 'template<class _BiIter> auto std::__cxx11::operator<=>(const sub_match<_BiIter>&, const sub_match<_BiIter>&)' (rewritten)
 1138 |     operator<=>(const sub_match<_BiIter>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/regex.h:1138:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::sub_match<_BiIter>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:596:5: note: candidate 20: 'template<class _Iterator>  requires  three_way_comparable<_Iterator, std::partial_ordering> constexpr std::compare_three_way_result_t<_Iterator, _Iterator> std::operator<=>(const reverse_iterator<_IteratorL>&, const reverse_iterator<_IteratorL>&)' (rewritten)
  596 |     operator<=>(const reverse_iterator<_Iterator>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:596:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::reverse_iterator<_IteratorL>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1741:5: note: candidate 21: 'template<class _Iterator>  requires  three_way_comparable<_Iterator, std::partial_ordering> constexpr std::compare_three_way_result_t<_Iterator, _Iterator> std::operator<=>(const move_iterator<_IteratorL>&, const move_iterator<_IteratorL>&)' (rewritten)
 1741 |     operator<=>(const move_iterator<_Iterator>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1741:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::move_iterator<_IteratorL>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4080:5: note: candidate 22: 'template<class _CharT, class _Traits, class _Alloc> constexpr decltype (__char_traits_cmp_cat<_Traits>(0)) std::operator<=>(const __cxx11::basic_string<_CharT, _Traits, _Alloc>&, const __cxx11::basic_string<_CharT, _Traits, _Alloc>&)' (rewritten)
 4080 |     operator<=>(const basic_string<_CharT, _Traits, _Alloc>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/basic_string.h:4080:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::basic_string<_CharT, _Traits, _Alloc>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/vector:68,
                 from C:/msys64/ucrt64/include/c++/15.2.0/functional:66,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:55:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_vector.h:2357:5: note: candidate 23: 'template<class _Tp, class _Alloc> constexpr std::__detail::__synth3way_t<_Iterator> std::operator<=>(const vector<_Tp, _Alloc>&, const vector<_Tp, _Alloc>&)' (rewritten)
 2357 |     operator<=>(const vector<_Tp, _Alloc>& __x, const vector<_Tp, _Alloc>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_vector.h:2357:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::vector<_Tp, _Alloc>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/functional:67:
C:/msys64/ucrt64/include/c++/15.2.0/array:312:5: note: candidate 24: 'template<class _Tp, long long unsigned int _Nm> constexpr std::__detail::__synth3way_t<_Iterator> std::operator<=>(const array<_Tp, _Nm>&, const array<_Tp, _Nm>&)' (rewritten)
  312 |     operator<=>(const array<_Tp, _Nm>& __a, const array<_Tp, _Nm>& __b)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/array:312:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::array<_Tp, _Nm>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:82:
C:/msys64/ucrt64/include/c++/15.2.0/variant:1360:5: note: candidate 25: 'template<class ... _Types>  requires (three_way_comparable<_Types, std::partial_ordering> && ...) constexpr std::common_comparison_category_t<typename std::__detail::__cmp3way_res_impl<_Types, _Types>::type ...> std::operator<=>(const variant<_Types ...>&, const variant<_Types ...>&)' (rewritten)
 1360 |     operator<=>(const variant<_Types...>& __v, const variant<_Types...>& __w)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/variant:1360:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::variant<_Types ...>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/deque:68,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:142:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_deque.h:2429:5: note: candidate 26: 'template<class _Tp, class _Alloc> std::__detail::__synth3way_t<_Iterator> std::operator<=>(const deque<_Tp, _Alloc>&, const deque<_Tp, _Alloc>&)' (rewritten)
 2429 |     operator<=>(const deque<_Tp, _Alloc>& __x, const deque<_Tp, _Alloc>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_deque.h:2429:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::deque<_Tp, _Alloc>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/list:67,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:153:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_list.h:2656:5: note: candidate 27: 'template<class _Tp, class _Alloc> std::__detail::__synth3way_t<_Iterator> std::operator<=>(const __cxx11::list<_Tp, _Alloc>&, const __cxx11::list<_Tp, _Alloc>&)' (rewritten)
 2656 |     operator<=>(const list<_Tp, _Alloc>& __x, const list<_Tp, _Alloc>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_list.h:2656:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::__cxx11::list<_Tp, _Alloc>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/map:65,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:155:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_map.h:1592:5: note: candidate 28: 'template<class _Key, class _Tp, class _Compare, class _Alloc> std::__detail::__synth3way_t<std::pair<const _Key, _Val> > std::operator<=>(const map<_Key, _Tp, _Compare, _Allocator>&, const map<_Key, _Tp, _Compare, _Allocator>&)' (rewritten)
 1592 |     operator<=>(const map<_Key, _Tp, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_map.h:1592:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::map<_Key, _Tp, _Compare, _Allocator>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/map:66:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multimap.h:1215:5: note: candidate 29: 'template<class _Key, class _Tp, class _Compare, class _Alloc> std::__detail::__synth3way_t<std::pair<const _Key, _Val> > std::operator<=>(const multimap<_Key, _Tp, _Compare, _Allocator>&, const multimap<_Key, _Tp, _Compare, _Allocator>&)' (rewritten)
 1215 |     operator<=>(const multimap<_Key, _Tp, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multimap.h:1215:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::multimap<_Key, _Tp, _Compare, _Allocator>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/queue:72,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:160:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_queue.h:488:5: note: candidate 30: 'template<class _Tp, class _Seq>  requires  three_way_comparable<_Seq, std::partial_ordering> std::compare_three_way_result_t<_Seq> std::operator<=>(const queue<_Tp, _Sequence>&, const queue<_Tp, _Sequence>&)' (rewritten)
  488 |     operator<=>(const queue<_Tp, _Seq>& __x, const queue<_Tp, _Seq>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_queue.h:488:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::queue<_Tp, _Sequence>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/set:65,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:161:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_set.h:1063:5: note: candidate 31: 'template<class _Key, class _Compare, class _Alloc> std::__detail::__synth3way_t<_Iterator> std::operator<=>(const set<_Key, _Compare, _Allocator>&, const set<_Key, _Compare, _Allocator>&)' (rewritten)
 1063 |     operator<=>(const set<_Key, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_set.h:1063:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::set<_Key, _Compare, _Allocator>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/set:66:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multiset.h:1046:5: note: candidate 32: 'template<class _Key, class _Compare, class _Alloc> std::__detail::__synth3way_t<_Iterator> std::operator<=>(const multiset<_Key, _Compare, _Allocator>&, const multiset<_Key, _Compare, _Allocator>&)' (rewritten)
 1046 |     operator<=>(const multiset<_Key, _Compare, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_multiset.h:1046:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::multiset<_Key, _Compare, _Allocator>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/stack:69,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:163:
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_stack.h:463:5: note: candidate 33: 'template<class _Tp, class _Seq>  requires  three_way_comparable<_Seq, std::partial_ordering> std::compare_three_way_result_t<_Seq> std::operator<=>(const stack<_Tp, _Sequence>&, const stack<_Tp, _Sequence>&)' (rewritten)
  463 |     operator<=>(const stack<_Tp, _Seq>& __x, const stack<_Tp, _Seq>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_stack.h:463:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::stack<_Tp, _Sequence>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/forward_list:42,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:178:
C:/msys64/ucrt64/include/c++/15.2.0/bits/forward_list.h:1995:5: note: candidate 34: 'template<class _Tp, class _Alloc> std::__detail::__synth3way_t<_Iterator> std::operator<=>(const forward_list<_Tp, _Alloc>&, const forward_list<_Tp, _Alloc>&)' (rewritten)
 1995 |     operator<=>(const forward_list<_Tp, _Alloc>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/forward_list.h:1995:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::forward_list<_Tp, _Alloc>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:96:
C:/msys64/ucrt64/include/c++/15.2.0/coroutine:160:3: note: candidate 35: 'constexpr std::strong_ordering std::__n4861::operator<=>(coroutine_handle<void>, coroutine_handle<void>)' (rewritten)
  160 |   operator<=>(coroutine_handle<> __a, coroutine_handle<> __b) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/coroutine:160:34: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'std::__n4861::coroutine_handle<void>'
  160 |   operator<=>(coroutine_handle<> __a, coroutine_handle<> __b) noexcept
      |               ~~~~~~~~~~~~~~~~~~~^~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/ios_base.h:48,
                 from C:/msys64/ucrt64/include/c++/15.2.0/streambuf:45,
                 from C:/msys64/ucrt64/include/c++/15.2.0/bits/streambuf_iterator.h:37,
                 from C:/msys64/ucrt64/include/c++/15.2.0/iterator:68,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:56:
C:/msys64/ucrt64/include/c++/15.2.0/system_error:318:3: note: candidate 36: 'std::strong_ordering std::operator<=>(const error_code&, const error_code&)' (rewritten)
  318 |   operator<=>(const error_code& __lhs, const error_code& __rhs) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:318:33: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'const std::error_code&'
  318 |   operator<=>(const error_code& __lhs, const error_code& __rhs) noexcept
      |               ~~~~~~~~~~~~~~~~~~^~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:500:3: note: candidate 37: 'std::strong_ordering std::operator<=>(const error_condition&, const error_condition&)' (rewritten)
  500 |   operator<=>(const error_condition& __lhs,
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/system_error:500:38: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'const std::error_condition&'
  500 |   operator<=>(const error_condition& __lhs,
      |               ~~~~~~~~~~~~~~~~~~~~~~~^~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/variant:48:
C:/msys64/ucrt64/include/c++/15.2.0/bits/monostate.h:50:3: note: candidate 38: 'constexpr std::strong_ordering std::operator<=>(monostate, monostate)' (rewritten)
   50 |   operator<=>(monostate, monostate) noexcept { return strong_ordering::equal; }
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/monostate.h:50:15: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'std::monostate'
   50 |   operator<=>(monostate, monostate) noexcept { return strong_ordering::equal; }
      |               ^~~~~~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:187:
C:/msys64/ucrt64/include/c++/15.2.0/thread:77:3: note: candidate 39: 'std::strong_ordering std::operator<=>(thread::id, thread::id)' (rewritten)
   77 |   operator<=>(thread::id __x, thread::id __y) noexcept
      |   ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/thread:77:26: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'std::thread::id'
   77 |   operator<=>(thread::id __x, thread::id __y) noexcept
      |               ~~~~~~~~~~~^~~
shown.cpp:7:15: note: candidate 40: 'operator<(int, int)' (built-in)
    7 |     cout << a < b;
      |     ~~~~~~~~~~^~~
shown.cpp:7:15: note: no known conversion for argument 1 from 'std::basic_ostream<char>' to 'int'
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:545:5: note: candidate 41: 'template<class _IteratorL, class _IteratorR> constexpr bool std::operator<(const reverse_iterator<_IteratorL>&, const reverse_iterator<_IteratorR>&) requires requires{{std::operator<::__x->base() > std::operator<::__y->base()} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];}'
  545 |     operator<(const reverse_iterator<_IteratorL>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:545:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::reverse_iterator<_IteratorL>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1689:5: note: candidate 42: 'template<class _IteratorL, class _IteratorR> constexpr bool std::operator<(const move_iterator<_IteratorL>&, const move_iterator<_IteratorR>&) requires requires{{std::operator<::__x->base() < std::operator<::__y->base()} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];}'
 1689 |     operator<(const move_iterator<_IteratorL>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_iterator.h:1689:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::move_iterator<_IteratorL>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:894:5: note: candidate 43: 'template<class _Tp, class _Dp, class _Up, class _Ep> bool std::operator<(const unique_ptr<_Tp, _Dp>&, const unique_ptr<_Up, _Ep>&)'
  894 |     operator<(const unique_ptr<_Tp, _Dp>& __x,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:894:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::unique_ptr<_Tp, _Dp>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:907:5: note: candidate 44: 'template<class _Tp, class _Dp> bool std::operator<(const unique_ptr<_Tp, _Dp>&, nullptr_t)'
  907 |     operator<(const unique_ptr<_Tp, _Dp>& __x, nullptr_t)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:907:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::unique_ptr<_Tp, _Dp>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:917:5: note: candidate 45: 'template<class _Tp, class _Dp> bool std::operator<(nullptr_t, const unique_ptr<_Tp, _Dp>&)'
  917 |     operator<(nullptr_t, const unique_ptr<_Tp, _Dp>& __x)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:917:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::unique_ptr<_Tp, _Dp>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1474:5: note: candidate 46: 'template<class _Tp, class _Up> constexpr std::__optional_lt_t<_Tp, _Up> std::operator<(const optional<_Tp>&, const optional<_Up>&)'
 1474 |     operator<(const optional<_Tp>& __lhs, const optional<_Up>& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1474:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::optional<_Tp>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1624:5: note: candidate 47: 'template<class _Tp, class _Up>  requires !(__is_optional_v<_Up>) constexpr std::__optional_lt_t<_Tp, _Up> std::operator<(const optional<_Tp>&, const _Up&)'
 1624 |     operator< [[nodiscard]] (const optional<_Tp>& __lhs, const _Up& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1624:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::optional<_Tp>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/optional:1631:5: note: candidate 48: 'template<class _Tp, class _Up>  requires !(__is_optional_v<_Tp>) constexpr std::__optional_lt_t<_Tp, _Up> std::operator<(const _Tp&, const optional<_Up>&)'
 1631 |     operator< [[nodiscard]] (const _Tp& __lhs, const optional<_Up>& __rhs)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/optional:1631:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::optional<_Up>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/variant:1297:5: note: candidate 49: 'template<class ... _Types>  requires (requires(const _Types& __t) {{__t < __t} -> decltype(auto) [requires std::convertible_to<<placeholder>, bool>];} && ...) constexpr bool std::operator<(const variant<_Types ...>&, const variant<_Types ...>&)'
 1297 |     operator< [[nodiscard]] (const variant<_Types...>& __lhs,
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/variant:1297:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::variant<_Types ...>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_queue.h:453:5: note: candidate 50: 'template<class _Tp, class _Seq> bool std::operator<(const queue<_Tp, _Sequence>&, const queue<_Tp, _Sequence>&)'
  453 |     operator<(const queue<_Tp, _Seq>& __x, const queue<_Tp, _Seq>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_queue.h:453:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::queue<_Tp, _Sequence>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_stack.h:428:5: note: candidate 51: 'template<class _Tp, class _Seq> bool std::operator<(const stack<_Tp, _Sequence>&, const stack<_Tp, _Sequence>&)'
  428 |     operator<(const stack<_Tp, _Seq>& __x, const stack<_Tp, _Seq>& __y)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/stl_stack.h:428:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::stack<_Tp, _Sequence>'
    7 |     cout << a < b;
      |                 ^
In file included from C:/msys64/ucrt64/include/c++/15.2.0/valarray:607,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:169:
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: candidate 52: 'template<class _Dom1, class _Dom2> std::_Expr<std::__detail::_BinClos<std::__less, std::_Expr, std::_Expr, _Dom1, _Dom2>, typename std::__fun<std::__less, typename _Dom1::value_type>::result_type> std::operator<(const _Expr<_Dom1, typename _Dom1::value_type>&, const _Expr<_Dom2, typename _Dom2::value_type>&)'
  421 |     _DEFINE_EXPR_BINARY_OPERATOR(<, struct std::__less)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::_Expr<_Dom1, typename _Dom1::value_type>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: candidate 53: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__less, std::_Expr, std::_Constant, _Dom, typename _Dom::value_type>, typename std::__fun<std::__less, typename _Dom1::value_type>::result_type> std::operator<(const _Expr<_Dom1, typename _Dom1::value_type>&, const typename _Dom::value_type&)'
  421 |     _DEFINE_EXPR_BINARY_OPERATOR(<, struct std::__less)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::_Expr<_Dom1, typename _Dom1::value_type>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: candidate 54: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__less, std::_Constant, std::_Expr, typename _Dom::value_type, _Dom>, typename std::__fun<std::__less, typename _Dom1::value_type>::result_type> std::operator<(const typename _Dom::value_type&, const _Expr<_Dom1, typename _Dom1::value_type>&)'
  421 |     _DEFINE_EXPR_BINARY_OPERATOR(<, struct std::__less)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::_Expr<_Dom1, typename _Dom1::value_type>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: candidate 55: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__less, std::_Expr, std::_ValArray, _Dom, typename _Dom::value_type>, typename std::__fun<std::__less, typename _Dom1::value_type>::result_type> std::operator<(const _Expr<_Dom1, typename _Dom1::value_type>&, const valarray<typename _Dom::value_type>&)'
  421 |     _DEFINE_EXPR_BINARY_OPERATOR(<, struct std::__less)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::_Expr<_Dom1, typename _Dom1::value_type>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: candidate 56: 'template<class _Dom> std::_Expr<std::__detail::_BinClos<std::__less, std::_ValArray, std::_Expr, typename _Dom::value_type, _Dom>, typename std::__fun<std::__less, typename _Dom1::value_type>::result_type> std::operator<(const valarray<typename _Dom::value_type>&, const _Expr<_Dom1, typename _Dom1::value_type>&)'
  421 |     _DEFINE_EXPR_BINARY_OPERATOR(<, struct std::__less)
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/valarray_after.h:421:5: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::_Expr<_Dom1, typename _Dom1::value_type>' and 'int'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1212:1: note: candidate 57: 'template<class _Tp> std::_Expr<std::__detail::_BinClos<std::__less, std::_ValArray, std::_ValArray, _Tp, _Tp>, typename std::__fun<std::__less, _Tp>::result_type> std::operator<(const valarray<_Tp>&, const valarray<_Tp>&)'
 1212 | _DEFINE_BINARY_OPERATOR(<, __less)
      | ^~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1212:1: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::valarray<_Tp>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1212:1: note: candidate 58: 'template<class _Tp> std::_Expr<std::__detail::_BinClos<std::__less, std::_ValArray, std::_Constant, _Tp, _Tp>, typename std::__fun<std::__less, _Tp>::result_type> std::operator<(const valarray<_Tp>&, const typename valarray<_Tp>::value_type&)'
 1212 | _DEFINE_BINARY_OPERATOR(<, __less)
      | ^~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1212:1: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   'std::basic_ostream<char>' is not derived from 'const std::valarray<_Tp>'
    7 |     cout << a < b;
      |                 ^
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1212:1: note: candidate 59: 'template<class _Tp> std::_Expr<std::__detail::_BinClos<std::__less, std::_Constant, std::_ValArray, _Tp, _Tp>, typename std::__fun<std::__less, _Tp>::result_type> std::operator<(const typename valarray<_Tp>::value_type&, const valarray<_Tp>&)'
 1212 | _DEFINE_BINARY_OPERATOR(<, __less)
      | ^~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/valarray:1212:1: note: template argument deduction/substitution failed:
shown.cpp:7:17: note:   mismatched types 'const std::valarray<_Tp>' and 'int'
    7 |     cout << a < b;
      |                 ^
```
