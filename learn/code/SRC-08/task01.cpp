#include <bits/stdc++.h>
#include "search.hpp"
using namespace std;
int main(){I64 l,r,c;cin>>l>>r>>c;auto f=[c](I64 x){return (x-c)*(x-c);};cout<<discrete_convex_min(l,r,f)<<'\n';}