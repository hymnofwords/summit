#include <bits/stdc++.h>
#include "bits.hpp"
using namespace std;
int main(){int n,k;cin>>n>>k;vector<Word>a(n);for(auto&x:a)cin>>x;cout<<largest_mask(a,k,20)<<'\n';}