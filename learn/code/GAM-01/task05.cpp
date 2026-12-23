#include <bits/stdc++.h>
#include "game.hpp"
using namespace std;
int main(){int p,q;cin>>p>>q;vector<int>partner(2*p);for(int j=0;j<p;++j){int size;cin>>size;partner[2*j]=2*j+1;partner[2*j+1]=2*j;}while(q--){int i,x;cin>>i>>x;auto [v,r]=mirror_reply(partner,i,x);cout<<v<<' '<<r<<'\n';}}