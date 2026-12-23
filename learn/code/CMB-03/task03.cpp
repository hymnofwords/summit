#include <bits/stdc++.h>
#include "generation.hpp"
using namespace std;
int main(){int n,k;cin>>n>>k;vector<int>c(k);for(int&x:c)cin>>x;if(!next_combination(c,n))cout<<-1<<'\n';else for(int i=0;i<k;++i)cout<<c[i]<<(i+1==k?'\n':' ');}