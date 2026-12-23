```output
intll-scanf.cpp: In function 'int main()':
intll-scanf.cpp:11:13: warning: format '%d' expects argument of type 'int*', but argument 2 has type 'long long int*' [-Wformat=]
   11 |     scanf("%d", &x);
      |            ~^   ~~
      |             |   |
      |             |   long long int*
      |             int*
      |            %lld
```
