#include <bits/stdc++.h>
#include "game.hpp"
using namespace std;
int main(){int n,m;cin>>n>>m;vector<int>a(m);for(int&x:a)cin>>x;cout<<(subtraction(n,a)[n]?"WIN":"LOSE")<<'\n';}