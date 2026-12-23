#include <bits/stdc++.h>
#include "mono.hpp"
using namespace std;
int main(){int n,k;cin>>n>>k;MinQueue q;bool first=true;for(int i=0;i<n;++i){I64 x;cin>>x;q.push(x);if(i+1>=k){if(!first)cout<<' ';first=false;cout<<q.min();q.pop();}}cout<<'\n';}