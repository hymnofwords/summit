#include <bits/stdc++.h>
#include "search.hpp"
using namespace std;
int main(){I64 l,r,a,b;cin>>l>>r>>a>>b;auto f=[&](I64 x){return abs(x-a)+abs(x-b);};cout<<f(ternary_integer(l,r,f))<<'\n';}