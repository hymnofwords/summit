#include <bits/stdc++.h>
#include "game.hpp"
using namespace std;
int main(){int n,m,s;cin>>n>>m>>s;vector<vector<int>>g(n);for(int i=0,u,v;i<m;++i){cin>>u>>v;g[u].push_back(v);}cout<<(game_dag(g)[s]?"WIN":"LOSE")<<'\n';}