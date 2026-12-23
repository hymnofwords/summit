#include <bits/stdc++.h>
#include "game.hpp"
using namespace std;
int main(){int n;cin>>n;vector<U64>a(n);for(auto&x:a)cin>>x;auto [i,x]=nim_move(a);if(i<0)cout<<-1<<'\n';else cout<<i<<' '<<x<<'\n';}