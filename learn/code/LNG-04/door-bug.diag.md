```output
door-bug.cpp: In function 'int main()':
door-bug.cpp:6:10: error: ambiguous overload for 'operator<<' (operand types are 'std::ostream' {aka 'std::basic_ostream<char>'} and '__int128')
    6 |     cout << x << "\n";
      |     ~~~~ ^~ ~
      |     |       |
      |     |       __int128
      |     std::ostream {aka std::basic_ostream<char>}
door-bug.cpp:6:10: note: there are 96 candidates
    6 |     cout << x << "\n";
      |     ~~~~~^~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/bits/unique_ptr.h:43,
                 from C:/msys64/ucrt64/include/c++/15.2.0/memory:80,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:58,
                 from door-bug.cpp:1:
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:174:7: note: candidate 1: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(long int) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  174 |       operator<<(long __n)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:178:7: note: candidate 2: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(long unsigned int) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  178 |       operator<<(unsigned long __n)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:182:7: note: candidate 3: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(bool) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  182 |       operator<<(bool __n)
      |       ^~~~~~~~
In file included from C:/msys64/ucrt64/include/c++/15.2.0/ostream:294,
                 from C:/msys64/ucrt64/include/c++/15.2.0/istream:43,
                 from C:/msys64/ucrt64/include/c++/15.2.0/sstream:42,
                 from C:/msys64/ucrt64/include/c++/15.2.0/complex:50,
                 from C:/msys64/ucrt64/include/c++/15.2.0/x86_64-w64-mingw32/bits/stdc++.h:141:
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.tcc:100:5: note: candidate 4: 'std::basic_ostream<_CharT, _Traits>& std::basic_ostream<_CharT, _Traits>::operator<<(short int) [with _CharT = char; _Traits = std::char_traits<char>]'
  100 |     basic_ostream<_CharT, _Traits>::
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:189:7: note: candidate 5: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(short unsigned int) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  189 |       operator<<(unsigned short __n)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.tcc:114:5: note: candidate 6: 'std::basic_ostream<_CharT, _Traits>& std::basic_ostream<_CharT, _Traits>::operator<<(int) [with _CharT = char; _Traits = std::char_traits<char>]'
  114 |     basic_ostream<_CharT, _Traits>::
      |     ^~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:200:7: note: candidate 7: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(unsigned int) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  200 |       operator<<(unsigned int __n)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:211:7: note: candidate 8: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(long long int) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  211 |       operator<<(long long __n)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:215:7: note: candidate 9: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(long long unsigned int) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  215 |       operator<<(unsigned long long __n)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:231:7: note: candidate 10: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(double) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  231 |       operator<<(double __f)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:235:7: note: candidate 11: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(float) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  235 |       operator<<(float __f)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:243:7: note: candidate 12: 'std::basic_ostream<_CharT, _Traits>::__ostream_type& std::basic_ostream<_CharT, _Traits>::operator<<(long double) [with _CharT = char; _Traits = std::char_traits<char>; __ostream_type = std::basic_ostream<char>]'
  243 |       operator<<(long double __f)
      |       ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:636:5: note: candidate 13: 'std::basic_ostream<_CharT, _Traits>& std::operator<<(basic_ostream<_CharT, _Traits>&, char) [with _CharT = char; _Traits = char_traits<char>]'
  636 |     operator<<(basic_ostream<_CharT, _Traits>& __out, char __c)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:642:5: note: candidate 14: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, char) [with _Traits = char_traits<char>]'
  642 |     operator<<(basic_ostream<char, _Traits>& __out, char __c)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:653:5: note: candidate 15: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, signed char) [with _Traits = char_traits<char>]'
  653 |     operator<<(basic_ostream<char, _Traits>& __out, signed char __c)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:658:5: note: candidate 16: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, unsigned char) [with _Traits = char_traits<char>]'
  658 |     operator<<(basic_ostream<char, _Traits>& __out, unsigned char __c)
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:667:5: note: candidate 17: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, wchar_t) [with _Traits = char_traits<char>]' (deleted)
  667 |     operator<<(basic_ostream<char, _Traits>&, wchar_t) = delete;
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:672:5: note: candidate 18: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, char8_t) [with _Traits = char_traits<char>]' (deleted)
  672 |     operator<<(basic_ostream<char, _Traits>&, char8_t) = delete;
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:677:5: note: candidate 19: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, char16_t) [with _Traits = char_traits<char>]' (deleted)
  677 |     operator<<(basic_ostream<char, _Traits>&, char16_t) = delete;
      |     ^~~~~~~~
C:/msys64/ucrt64/include/c++/15.2.0/bits/ostream.h:681:5: note: candidate 20: 'std::basic_ostream<char, _Traits>& std::operator<<(basic_ostream<char, _Traits>&, char32_t) [with _Traits = char_traits<char>]' (deleted)
  681 |     operator<<(basic_ostream<char, _Traits>&, char32_t) = delete;
      |     ^~~~~~~~
```
