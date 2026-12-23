#include <bits/stdc++.h>
#include "bits.hpp"
using namespace std;
int main(){int n;cin>>n;vector<Word>a(n);for(auto&x:a)cin>>x;cout<<pair_xor_sum(a,20)<<'\n';}