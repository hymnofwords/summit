#include <bits/stdc++.h>
#include "game.hpp"
using namespace std;
int main(){int d;cin>>d;vector<I64>a(1u<<d);for(auto&x:a)cin>>x;cout<<minimax(a,d)<<'\n';}