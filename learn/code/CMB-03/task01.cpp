#include <bits/stdc++.h>
#include "generation.hpp"
using namespace std;
int main(){int n;U64 r;cin>>n>>r;auto p=unrank(n,r);for(int i=0;i<n;++i)cout<<p[i]<<(i+1==n?'\n':' ');}